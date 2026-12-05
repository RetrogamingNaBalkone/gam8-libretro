// SPDX-License-Identifier: GPL-2.0-or-later
#include "../third_party/libretro.h"
#include "machine.h"
#include <stdio.h>
#if defined(_MSC_VER) && _MSC_VER < 1900
#define snprintf _snprintf
#endif
#include <stdlib.h>
#include <string.h>

static retro_environment_t env;
static retro_video_refresh_t video;
static retro_audio_sample_t audio;
static retro_audio_sample_batch_t batch;
static retro_input_poll_t poll;
static retro_input_state_t input;
static retro_log_printf_t logger;
static const struct retro_vfs_interface *vfs;
#ifdef GAM8_TWO_PLAYER
enum { SCREEN_COUNT = 2 };
#else
enum { SCREEN_COUNT = 1 };
#endif
enum { FRAME_WIDTH = WIDTH * SCREEN_COUNT, PIXELS = FRAME_WIDTH * HEIGHT };
enum { PALETTE_GROUP_WIDTH = 4 };
static machine_t machines[2];
#define machine (machines[0])
static uint8_t second_lcd[WIDTH * HEIGHT];
static int16_t second_pcm[1600];
static uint8_t *cart, bios[4096], lcd[WIDTH * HEIGHT];
static cart_t cartridge;
static uint32_t history[PIXELS], palette32[4], cart_id, bios_id;
static uint16_t palette565[4];
static uint32_t palette_groups[256][PALETTE_GROUP_WIDTH];
// Version 1 identified the board from the cartridge CRC and size alone.
static unsigned state_version = 1;
static uint16_t frame565[PIXELS];
static int16_t pcm[1600];
static unsigned ghost;
static bool valid_history, rgb565, pad[2] = {true, true};
static bool can_dupe, pending_options, reset_history;
static char preset[4096], default_preset[4096];

#ifndef GAM8_TWO_PLAYER
static bool error_message(const char *message);
#include "netplay.inc"
#endif

static struct retro_core_option_v2_definition defs[] = {
    {"gamate_palette",
     "Color palette",
     NULL,
     "Select the four LCD colors. Custom reads the cartridge's Pico INI, then default.ini.",
     NULL,
     NULL,
     {{"mame", "MAME (default)"},
      {"pico", "Pico"},
      {"gray", "Grayscale"},
       {"gb_dmg", "Game Boy DMG"},
       {"gb_pocket", "Game Boy Pocket"},
       {"sgb_1a", "Super Game Boy (1-A)"},
       {"game_com", "game.com"},
       {"tv_link", "TV-Link"},
       {"tv_link_inverted", "TV-Link Inverted"},
       {"game", "Custom (INI)"},
      {NULL, NULL}},
     "mame"},
    {"gamate_ghost",
     "LCD ghosting",
     NULL,
     "Blend each pixel with the previous frame.",
     NULL,
     NULL,
     {{"off", "Off"},
      {"light", "Light (25%)"},
      {"medium", "Medium (50%)"},
      {"strong", "Strong (75%)"},
      {NULL, NULL}},
     "off"},
    {"gamate_bios",
     "BIOS (restart)",
     NULL,
     "Auto prefers UMC when both revisions are available.",
     NULL,
     NULL,
     {{"auto", "Auto"}, {"umc", "UMC"}, {"bit", "BIT"}, {NULL, NULL}},
     "auto"},
    {"gamate_mapper",
     "Cartridge board (restart)",
     NULL,
     "Select 4-in-1 for a patched 128 KiB multicart. Known dumps always use their original board.",
     NULL,
     NULL,
     {{"auto", "Auto"}, {"4in1", "4-in-1"}, {NULL, NULL}},
     "auto"},
    {0}};

void retro_set_environment(retro_environment_t cb)
{
    env = cb;
    unsigned version = 0;
    env(RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION, &version);
    if (version >= 2) {
        static struct retro_core_option_v2_category categories[] = {{0}};
        static struct retro_core_options_v2 opts = {categories, defs};
        env(RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2, &opts);
    } else {
        static struct retro_variable vars[] = {
            {"gamate_palette",
             "Color palette; mame|pico|gray|gb_dmg|gb_pocket|sgb_1a|game_com|tv_link|tv_link_inverted|game"},
            {"gamate_ghost", "LCD ghosting; off|light|medium|strong"},
            {"gamate_bios", "BIOS (restart); auto|umc|bit"},
            {"gamate_mapper", "Cartridge board (restart); auto|4in1"},
            {NULL, NULL}};
        env(RETRO_ENVIRONMENT_SET_VARIABLES, vars);
    }
}
void retro_set_video_refresh(retro_video_refresh_t cb) { video = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) { audio = cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { batch = cb; }
void retro_set_input_poll(retro_input_poll_t cb) { poll = cb; }
void retro_set_input_state(retro_input_state_t cb) { input = cb; }
void retro_set_controller_port_device(unsigned port, unsigned device)
{
    if (port < SCREEN_COUNT)
        pad[port] = (device & RETRO_DEVICE_MASK) == RETRO_DEVICE_JOYPAD;
}

void retro_init(void)
{
    struct retro_log_callback log = {0};
    struct retro_vfs_interface_info files = {1, NULL};
    logger = env(RETRO_ENVIRONMENT_GET_LOG_INTERFACE, &log) ? log.log : NULL;
    vfs = env(RETRO_ENVIRONMENT_GET_VFS_INTERFACE, &files) ? files.iface : NULL;
    pad[0] = pad[1] = true;
}
unsigned retro_api_version(void) { return RETRO_API_VERSION; }
void retro_get_system_info(struct retro_system_info *info)
{
    memset(info, 0, sizeof(*info));
#ifdef GAM8_TWO_PLAYER
    info->library_name = "Gam82P";
#else
    info->library_name = "Gam8";
#endif
    info->library_version = "0.2";
    info->valid_extensions = "bin";
}
void retro_get_system_av_info(struct retro_system_av_info *info)
{
    info->geometry.base_width = info->geometry.max_width = FRAME_WIDTH;
    info->geometry.base_height = info->geometry.max_height = HEIGHT;
    info->geometry.aspect_ratio = (float)FRAME_WIDTH / HEIGHT;
    info->timing.fps = 60.8093;
    info->timing.sample_rate = SAMPLE_RATE;
}
static const char *option(const char *key, const char *fallback)
{
    struct retro_variable var = {key, NULL};
    return env(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value ? var.value : fallback;
}

// Read up to capacity bytes. Return -1 if the file could not be opened.
static int64_t read_file(const char *path, void *data, size_t capacity)
{
    if (vfs) {
        struct retro_vfs_file_handle *f = vfs->open(path, RETRO_VFS_FILE_ACCESS_READ, 0);
        if (!f)
            return -1;
        int64_t n = vfs->read(f, data, capacity);
        vfs->close(f);
        return n < 0 ? 0 : n;
    }
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    size_t n = fread(data, 1, capacity, f);
    if (ferror(f))
        n = 0;
    fclose(f);
    return (int64_t)n;
}

static bool parse_palette(char *p, uint32_t *out)
{
    if (strncmp(p, "[palette]", 9))
        return false;
    p += 9;
    for (unsigned i = 0; i < 4; ++i) {
        size_t breaks = strspn(p, "\r\n");
        if (!breaks)
            return false;
        p += breaks;
        if (strncmp(p, "rgb", 3) || p[3] != '0' + (int)i || p[4] != '=')
            return false;
        p += 5;
        if (strspn(p, "0123456789abcdefABCDEF") != 6)
            return false;
        out[i] = (uint32_t)strtoul(p, NULL, 16);
        p += 6;
    }
    return p[strspn(p, "\r\n")] == 0;
}

static bool read_palette(const char *path, uint32_t *out)
{
    char buf[512];
    int64_t n = path[0] ? read_file(path, buf, sizeof(buf)) : -1;
    if (n < 0)
        return false;
    if (n > 0 && n < (int64_t)sizeof(buf) && !memchr(buf, 0, (size_t)n)) {
        buf[n] = 0;
        if (parse_palette(buf, out))
            return true;
    }
    if (logger)
        logger(RETRO_LOG_WARN, "Invalid or unreadable palette: %s\n", path);
    return false;
}

static inline uint16_t pack565(uint32_t color)
{
    return (uint16_t)(((color >> 8) & 0xf800) | ((color >> 5) & 0x7e0) | ((color >> 3) & 31u));
}

static void options(void)
{
    static const struct {
        const char *id;
        uint32_t rgb[4];
    } palettes[] = {
        {"mame", {0x6ba64a, 0x437a63, 0x255955, 0x12424c}},
        {"pico", {0xccffff, 0xffb266, 0xcc0066, 0x663300}},
        {"gray", {0xffffff, 0xaaaaaa, 0x555555, 0x000000}},
        {"gb_dmg", {0x578200, 0x317400, 0x005121, 0x00420c}},
        {"gb_pocket", {0xa7b19a, 0x86927c, 0x535f49, 0x2a3325}},
        {"sgb_1a", {0xf8e8c8, 0xd89048, 0xa82820, 0x301850}},
        {"game_com", {0xa7bf6b, 0x6f8f4f, 0x0f4f2f, 0x000000}},
        {"tv_link", {0x000000, 0x004855, 0x0091aa, 0xffffff}},
        {"tv_link_inverted", {0xffffff, 0x0091aa, 0x004855, 0x000000}},
    };
    const char *choice = option("gamate_palette", "mame");
    const uint32_t *next = palettes[0].rgb;
    uint32_t custom[4];
    if (!strcmp(choice, "game")) {
        if (read_palette(preset, custom) ||
            (strcmp(preset, default_preset) && read_palette(default_preset, custom)))
            next = custom;
    } else {
        for (size_t i = 0; i < sizeof(palettes) / sizeof(palettes[0]); ++i) {
            if (!strcmp(choice, palettes[i].id)) {
                next = palettes[i].rgb;
                break;
            }
        }
    }
    if (memcmp(palette32, next, sizeof(palette32))) {
        valid_history = false;
        memcpy(palette32, next, sizeof(palette32));
        for (size_t i = 0; i < sizeof(palette565) / sizeof(*palette565); ++i)
            palette565[i] = pack565(next[i]);
        for (unsigned group = 0; group < 256; ++group)
            for (unsigned i = 0; i < PALETTE_GROUP_WIDTH; ++i)
                palette_groups[group][i] = next[(group >> (2 * i)) & 3u];
    }
    choice = option("gamate_ghost", "off");
    ghost = !strcmp(choice, "strong")   ? 3
            : !strcmp(choice, "medium") ? 2
            : !strcmp(choice, "light")  ? 1
                                        : 0;
}

static void preset_path(const char *system, const char *path)
{
    int n = snprintf(default_preset, sizeof(default_preset), "%s/gamate/palettes/default.ini",
                     system);
    if (n < 0 || (size_t)n >= sizeof(default_preset))
        default_preset[0] = 0;

    struct retro_game_info_ext *ext = NULL;
    const char *base = path ? path : "";
    for (const char *p = base; *p; ++p)
        if (*p == '/' || *p == '\\' || *p == '#')
            base = p + 1;
    size_t len = strlen(base);
    const char *dot = strrchr(base, '.');
    if (dot)
        len = (size_t)(dot - base);
    if (env(RETRO_ENVIRONMENT_GET_GAME_INFO_EXT, &ext) && ext && ext->name && *ext->name) {
        base = ext->name;
        len = strlen(base);
    }
    preset[0] = 0;
    if (!len || len > 1024 || strpbrk(base, "/\\") || !strcmp(base, ".."))
        return;
    n = snprintf(preset, sizeof(preset), "%s/gamate/palettes/%.*s.ini", system, (int)len, base);
    if (n < 0 || (size_t)n >= sizeof(preset))
        preset[0] = 0;
}

static bool read_firmware(const char *system, const char *filename, uint32_t expected)
{
    char path[4096];
    uint8_t bytes[4097];
    int n = snprintf(path, sizeof(path), "%s/%s", system, filename);
    if (n < 0 || (size_t)n >= sizeof(path))
        return false;
    int64_t size = read_file(path, bytes, sizeof(bytes));
    if (size != sizeof(bios) || gamate_crc32(bytes, size) != expected) {
        if (logger && size >= 0)
            logger(RETRO_LOG_WARN, "Invalid BIOS %s (expected 4096 bytes, CRC %08x)\n",
                   path, expected);
        return false;
    }
    memcpy(bios, bytes, sizeof(bios));
    bios_id = expected;
    if (logger)
        logger(RETRO_LOG_INFO, "Loaded %s BIOS from %s (CRC %08x)\n",
               expected == 0x07090415 ? "UMC" : "BIT", path, expected);
    return true;
}

static bool load_firmware(const char *system, const char *mode)
{
    static const struct {
        const char *mode;
        const char *mame;
        const char *no_intro;
        uint32_t crc;
    } revisions[] = {
        {"umc", "gamate_bios_umc.bin", "[BIOS] Gamate (World).bin", 0x07090415},
        {"bit", "gamate_bios_bit.bin", "[BIOS] Gamate (World) (Rev 1).bin", 0x03a5f3a7},
    };
    bool automatic = strcmp(mode, "umc") && strcmp(mode, "bit");
    for (size_t i = 0; i < sizeof(revisions) / sizeof(revisions[0]); ++i) {
        if (!automatic && strcmp(mode, revisions[i].mode))
            continue;
        if (read_firmware(system, revisions[i].mame, revisions[i].crc) ||
            read_firmware(system, revisions[i].no_intro, revisions[i].crc))
            return true;
    }
    return false;
}

static bool error_message(const char *message)
{
    struct retro_message msg = {message, 300};
    if (logger)
        logger(RETRO_LOG_ERROR, "%s\n", message);
    env(RETRO_ENVIRONMENT_SET_MESSAGE, &msg);
    return false;
}
#define BUTTON(port, id, label)                                                                          \
    {                                                                                              \
        port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_##id, label                              \
    }
bool retro_load_game(const struct retro_game_info *game)
{
    static struct retro_input_descriptor buttons[] = {
        BUTTON(0, UP, "Up"), BUTTON(0, DOWN, "Down"),
        BUTTON(0, LEFT, "Left"), BUTTON(0, RIGHT, "Right"),
        BUTTON(0, A, "A"), BUTTON(0, B, "B"),
        BUTTON(0, START, "Start/Pause"), BUTTON(0, SELECT, "Select"),
#ifdef GAM8_TWO_PLAYER
        BUTTON(1, UP, "Up"), BUTTON(1, DOWN, "Down"),
        BUTTON(1, LEFT, "Left"), BUTTON(1, RIGHT, "Right"),
        BUTTON(1, A, "A"), BUTTON(1, B, "B"),
        BUTTON(1, START, "Start/Pause"), BUTTON(1, SELECT, "Select"),
#endif
        {0}
    };
    const char *system = NULL;
    if (cart || !game || !game->data)
        return error_message("Invalid Gamate cartridge.");
    if (!machine_cart_size_supported(game->size))
        return error_message("Unsupported Gamate ROM size. Expected 16, 32, 64, 128, 256 or 512 KiB.");
    if (!env(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY, &system) || !system)
        return error_message("Set the frontend system directory for the Gamate BIOS.");
    if (!load_firmware(system, option("gamate_bios", "auto")))
        return error_message("Place a valid BIOS for the selected revision in the System/BIOS "
                             "directory. Both No-Intro and MAME .bin names are supported.");
    enum retro_pixel_format fmt = RETRO_PIXEL_FORMAT_XRGB8888;
    rgb565 = !env(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt);
    if (rgb565) {
        fmt = RETRO_PIXEL_FORMAT_RGB565;
        if (!env(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt))
            return error_message("Frontend rejected Gamate video formats.");
    }
    cart = (uint8_t *)malloc(game->size);
    if (!cart)
        return error_message("Could not allocate cartridge memory.");
    memcpy(cart, game->data, game->size);
    cart_id = gamate_crc32(cart, game->size);
    bool use_multicart = !strcmp(option("gamate_mapper", "auto"), "4in1");
    enum board pcb = machine_board(cart_id, game->size, use_multicart);
    state_version = use_multicart && pcb != machine_board(cart_id, game->size, false) ? 2 : 1;
    machine_cart(&cartridge, cart, game->size, bios, pcb);
    machine_power(&machine, &cartridge);
    if (SCREEN_COUNT == 2)
        machine_power(&machines[1], &cartridge);
    bool duplicate = false;
    can_dupe = env(RETRO_ENVIRONMENT_GET_CAN_DUPE, &duplicate) && duplicate;
    memset(history, 0, sizeof(history));
    memset(frame565, 0, sizeof(frame565));
    valid_history = false;
    pending_options = reset_history = false;
    preset_path(system, game->path);
    options();
    env(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, buttons);
#ifndef GAM8_TWO_PLAYER
    env(RETRO_ENVIRONMENT_SET_NETPACKET_INTERFACE, (void *)&net_callbacks);
#endif
    return true;
}

void retro_reset(void)
{
#ifndef GAM8_TWO_PLAYER
    if (link_net.started) {
        link_net.reset_requested = true;
        return;
    }
#endif
    if (cart) {
        machine_reset(&machine);
        if (SCREEN_COUNT == 2)
            machine_reset(&machines[1]);
    }
    valid_history = false;
}
void retro_unload_game(void)
{
#ifndef GAM8_TWO_PLAYER
    net_stop();
#endif
    machines[0].cart = machines[1].cart = NULL;
    cartridge = (cart_t){0};
    free(cart);
    cart = NULL;
    valid_history = false;
}
void retro_deinit(void)
{
    retro_unload_game();
    vfs = NULL;
    logger = NULL;
}
static unsigned blend_channel(uint8_t target, uint8_t prev, unsigned weight)
{
    unsigned mixed = (target * (4 - weight) + prev * weight) >> 2;
    /* Finish the fade if integer rounding would retain the old value forever. */
    return mixed == prev ? target : mixed;
}

static inline uint32_t blend_color(uint32_t target, uint32_t prev, unsigned weight)
{
    return (blend_channel(target >> 16, prev >> 16, weight) << 16) |
           (blend_channel(target >> 8, prev >> 8, weight) << 8) |
           blend_channel(target, prev, weight);
}

static uint8_t buttons(unsigned port)
{
    static const unsigned ids[] = {RETRO_DEVICE_ID_JOYPAD_UP,    RETRO_DEVICE_ID_JOYPAD_DOWN,
                                   RETRO_DEVICE_ID_JOYPAD_LEFT,  RETRO_DEVICE_ID_JOYPAD_RIGHT,
                                   RETRO_DEVICE_ID_JOYPAD_A,     RETRO_DEVICE_ID_JOYPAD_B,
                                   RETRO_DEVICE_ID_JOYPAD_START, RETRO_DEVICE_ID_JOYPAD_SELECT};
    uint8_t joy = 255;
    for (unsigned i = 0; pad[port] && i < 8; ++i)
        if (input(port, RETRO_DEVICE_JOYPAD, 0, ids[i]))
            joy &= ~(1u << i);
    return joy;
}

static void present_audio(size_t samples)
{
    if (batch)
        batch(pcm, samples);
    else if (audio)
        for (size_t i = 0; i < samples; ++i)
            audio(pcm[2 * i], pcm[2 * i + 1]);
}

static bool tennis_link_selected(const machine_t *endpoint)
{
    return endpoint->ram[0x286] == 1 && endpoint->ram[0x276] == 0x78;
}

static size_t run_linked_pair(uint8_t *screens[2], int16_t *sound[2])
{
    // Tennis can miss the first exchange if only one title loop sees Start.
    // Once both players select 2 PLAYERS, share the launch button until both
    // leave the title loop. The controllers stay independent on the court.
    if (cart_id == 0x93adefb1 && tennis_link_selected(&machines[0]) &&
        tennis_link_selected(&machines[1]) &&
        (!machines[0].ram[0x287] || !machines[1].ram[0x287]) &&
        !(machines[0].joy & machines[1].joy & 0x40)) {
        machines[0].joy &= ~0x40;
        machines[1].joy &= ~0x40;
    }
    return machine_linked_frame(machines, screens, sound);
}

static void present_video(bool repeat)
{
    if (repeat && can_dupe)
        video(NULL, FRAME_WIDTH, HEIGHT, 0);
    else
        video(rgb565 ? (void *)frame565 : (void *)history, FRAME_WIDTH, HEIGHT,
              FRAME_WIDTH * (rgb565 ? 2 : 4));
}

static inline unsigned palette_index4(const uint8_t *pixels)
{
    return pixels[0] | (pixels[1] << 2) | (pixels[2] << 4) | (pixels[3] << 6);
}

static void render_line(const uint8_t *source, size_t offset, unsigned weight)
{
    uint32_t *xrgb = history + offset;
    uint16_t *rgb = frame565 + offset;
    if (weight) {
        for (unsigned x = 0; x < WIDTH; x += PALETTE_GROUP_WIDTH) {
            const uint32_t *targets = palette_groups[palette_index4(source + x)];
            if (memcmp(targets, xrgb + x, sizeof(*palette_groups))) {
                for (unsigned i = 0; i < PALETTE_GROUP_WIDTH; ++i) {
                    uint32_t color = targets[i], prev = xrgb[x + i];
                    if (color != prev) {
                        color = blend_color(color, prev, weight);
                        xrgb[x + i] = color;
                        if (rgb565)
                            rgb[x + i] = pack565(color);
                    }
                }
            }
        }
    } else if (!rgb565) {
        for (unsigned x = 0; x < WIDTH; x += PALETTE_GROUP_WIDTH)
            memcpy(xrgb + x, palette_groups[palette_index4(source + x)], sizeof(*palette_groups));
    } else if (ghost) {
        for (unsigned x = 0; x < WIDTH; ++x) {
            xrgb[x] = palette32[source[x]];
            rgb[x] = palette565[source[x]];
        }
    } else {
        for (unsigned x = 0; x < WIDTH; ++x)
            rgb[x] = palette565[source[x]];
    }
}

static void render_video(uint8_t *screens[2], unsigned visible)
{
#ifdef GAMATE_BENCH_VIDEO_BEGIN
    GAMATE_BENCH_VIDEO_BEGIN();
#endif
    if (reset_history) {
        valid_history = false;
        reset_history = false;
    }
    unsigned weight = valid_history ? ghost : 0;
    for (unsigned row = 0; row < HEIGHT; ++row)
        for (unsigned screen = 0; screen < SCREEN_COUNT; ++screen)
            render_line(screens[visible + screen] + row * WIDTH,
                        row * FRAME_WIDTH + screen * WIDTH, weight);
    valid_history = ghost || !rgb565;
#ifdef GAMATE_BENCH_VIDEO_END
    GAMATE_BENCH_VIDEO_END();
#endif
}

void retro_run(void)
{
    if (!cart)
        return;
    const enum retro_av_enable_flags normal = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
    enum retro_av_enable_flags flags = normal;
    if (!env(RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE, &flags))
        flags = normal;
    bool show_video = (flags & RETRO_AV_ENABLE_VIDEO) != 0;
    bool send_audio = !(flags & RETRO_AV_ENABLE_HARD_DISABLE_AUDIO);
    bool update = false;
    if (env(RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE, &update) && update)
        pending_options = true;
    if (show_video && pending_options) {
        options();
        pending_options = false;
    }
    poll();
    uint8_t *screens[2] = {lcd, second_lcd};
    int16_t *sound[2] = {pcm, second_pcm};
    uint8_t joy = buttons(0);
    size_t samples;
    unsigned visible = 0;
#ifndef GAM8_TWO_PLAYER
    if (link_net.send && link_net.peer != NO_PEER && !link_net.mismatch) {
        if (net_waiting_for_frame(joy)) {
            present_video(true);
            // Keep the frontend's audio pacing while the emulated pair waits.
            if (send_audio) {
                size_t silence = (size_t)(SAMPLE_RATE / 60.8093);
                memset(pcm, 0, silence * 2 * sizeof(*pcm));
                present_audio(silence);
            }
            return;
        }
        samples = run_linked_pair(show_video ? screens : NULL, sound);
        visible = link_net.side;
        if (visible)
            memcpy(pcm, second_pcm, samples * 2 * sizeof(*pcm));
    } else
#endif
    if (SCREEN_COUNT == 2) {
        machine.joy = joy;
        machines[1].joy = buttons(1);
        samples = run_linked_pair(show_video ? screens : NULL, sound);
        for (size_t i = 0; i < samples * 2; ++i)
            pcm[i] = ((int)pcm[i] + second_pcm[i]) / 2;
    } else {
        machine.joy = joy;
        samples = machine_frame(&machine, show_video ? lcd : NULL, pcm);
    }
    if (show_video)
        render_video(screens, visible);
    present_video(!show_video);
    if (send_audio)
        present_audio(samples);
}
void *retro_get_memory_data(unsigned id)
{
    unsigned side = 0;
#ifndef GAM8_TWO_PLAYER
    if (link_net.started)
        side = link_net.side;
#endif
    return cart && id == RETRO_MEMORY_SYSTEM_RAM ? machines[side].ram : NULL;
}
size_t retro_get_memory_size(unsigned id)
{
    return cart && id == RETRO_MEMORY_SYSTEM_RAM ? sizeof(machine.ram) : 0;
}
unsigned retro_get_region(void) { return RETRO_REGION_NTSC; }
void retro_cheat_reset(void) {}
void retro_cheat_set(unsigned i, bool enabled, const char *code)
{
    (void)i;
    (void)enabled;
    (void)code;
}
bool retro_load_game_special(unsigned t, const struct retro_game_info *g, size_t n)
{
    (void)t;
    (void)g;
    (void)n;
    return false;
}
#include "state.inc"
