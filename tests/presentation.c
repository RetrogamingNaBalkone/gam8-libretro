/* Test the public frame callback with a synthetic machine and a memory VFS. */
#include "../src/core.c"
#define CHECK(test)                                                                                \
    do {                                                                                           \
        if (!(test)) {                                                                             \
            fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #test);                           \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)
static const char *ini, *shared_ini, *selected = "game", *strength = "off";
static uint32_t first, first_four[4];
static bool dirty = true;
static enum retro_av_enable_flags av_flags = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
static enum retro_savestate_context state_context;
static bool av_supported, duplicated;
static unsigned audio_calls;
static size_t last_samples;
static int16_t last_pcm[1600];
static struct retro_vfs_file_handle *open_ini(const char *p, unsigned mode, unsigned hints)
{
    (void)mode;
    (void)hints;
    if (ini && !strcmp(p, "system/gamate/palettes/test.ini"))
        return (struct retro_vfs_file_handle *)&ini;
    if (shared_ini && !strcmp(p, "system/gamate/palettes/default.ini"))
        return (struct retro_vfs_file_handle *)&shared_ini;
    return NULL;
}
static int close_ini(struct retro_vfs_file_handle *f)
{
    (void)f;
    return 0;
}
static int64_t read_ini(struct retro_vfs_file_handle *f, void *buf, uint64_t n)
{
    const char *content = *(const char **)f;
    size_t len = strlen(content);
    if (len > n)
        len = (size_t)n;
    memcpy(buf, content, len);
    return (int64_t)len;
}
static bool environment(unsigned cmd, void *data)
{
    if (cmd == RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE) {
        *(enum retro_av_enable_flags *)data = av_flags;
        return av_supported;
    }
    if (cmd == RETRO_ENVIRONMENT_GET_SAVESTATE_CONTEXT) {
        *(enum retro_savestate_context *)data = state_context;
        return true;
    }
    if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE) {
        *(bool *)data = dirty;
        dirty = false;
        return true;
    }
    if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE) {
        struct retro_variable *v = (struct retro_variable *)data;
        v->value = !strcmp(v->key, "gamate_palette") ? selected : strength;
        return true;
    }
    return false;
}
static void present(const void *p, unsigned w, unsigned h, size_t pitch)
{
    CHECK(w == FRAME_WIDTH && h == HEIGHT);
    duplicated = !p;
    if (!p) {
        CHECK(!pitch);
        return;
    }
    if (rgb565) {
        CHECK(pitch == FRAME_WIDTH * 2);
        first = *(const uint16_t *)p;
    } else {
        CHECK(pitch == FRAME_WIDTH * 4);
        first = *(const uint32_t *)p;
        memcpy(first_four, p, sizeof(first_four));
    }
}
static size_t sound(const int16_t *samples, size_t count)
{
    CHECK(count * 2 <= sizeof(last_pcm) / sizeof(*last_pcm));
    ++audio_calls;
    last_samples = count;
    memcpy(last_pcm, samples, count * 2 * sizeof(*samples));
    return count;
}

static void seed_ghost_history(void)
{
    strength = "medium";
    dirty = true;
    valid_history = false;
    memset(machine.vram, 0, sizeof(machine.vram));
    retro_run();
    CHECK(!first);
    for (unsigned i = 0; i < sizeof(machine.vram); i += 2)
        machine.vram[i] = 255;
    retro_run();
    CHECK(history[0] == 0x7f7f7f);
}

static void check_hidden_frames(void)
{
    static uint32_t previous[PIXELS];
    static uint16_t previous565[PIXELS];
    av_supported = true;
    for (unsigned format = 0; format < 2; ++format) {
        rgb565 = format != 0;
        seed_ghost_history();
        retro_run();
        uint32_t expected = first;
        for (unsigned dupes = 0; dupes < 2; ++dupes) {
            can_dupe = dupes != 0;
            seed_ghost_history();
            uint32_t previous_first = first;
            memcpy(previous, history, sizeof(previous));
            memcpy(previous565, frame565, sizeof(previous565));
            unsigned calls = audio_calls;
            av_flags = 0;
            retro_run();
            CHECK(duplicated == can_dupe && first == previous_first && audio_calls == calls + 1);
            CHECK(valid_history && !memcmp(previous, history, sizeof(previous)) &&
                  !memcmp(previous565, frame565, sizeof(previous565)));
            av_flags = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
            retro_run();
            CHECK(!duplicated && first == expected);
        }
    }
    can_dupe = rgb565 = false;
}

static void check_hard_audio_mute(void *state, size_t size)
{
    CHECK(retro_serialize(state, size));
    unsigned calls = audio_calls;
    av_flags = RETRO_AV_ENABLE_HARD_DISABLE_AUDIO;
    retro_run();
    CHECK(audio_calls == calls);
    av_flags = RETRO_AV_ENABLE_VIDEO;
    retro_run();
    CHECK(audio_calls == calls + 1);
    size_t count = last_samples;
    int16_t expected[1600];
    memcpy(expected, last_pcm, count * 2 * sizeof(*expected));
    CHECK(retro_unserialize(state, size));
    retro_run();
    retro_run();
    CHECK(last_samples == count && !memcmp(expected, last_pcm, count * 2 * sizeof(*expected)));
    av_flags = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
}

static void check_runahead_history(void *state, size_t size)
{
    const enum retro_savestate_context contexts[] = {
        RETRO_SAVESTATE_CONTEXT_RUNAHEAD_SAME_INSTANCE,
        RETRO_SAVESTATE_CONTEXT_RUNAHEAD_SAME_BINARY,
    };
    for (unsigned i = 0; i < sizeof(contexts) / sizeof(*contexts); ++i) {
        state_context = contexts[i];
        seed_ghost_history();
        av_flags = RETRO_AV_ENABLE_AUDIO;
        retro_run();
        CHECK(retro_serialize(state, size));
        av_flags = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
        retro_run();
        CHECK(first == 0xbfbfbf && retro_unserialize(state, size));
        CHECK(valid_history && history[0] == 0xbfbfbf);
        retro_run();
        CHECK(first == 0xdfdfdf);
    }
    state_context = RETRO_SAVESTATE_CONTEXT_NORMAL;
}

static void check_history_reset(void *state, size_t size)
{
    seed_ghost_history();
    CHECK(retro_serialize(state, size));
    reset_history = true;
    CHECK(retro_unserialize(state, size) && !valid_history && !reset_history);
    av_flags = RETRO_AV_ENABLE_AUDIO;
    retro_run();
    CHECK(!valid_history && first == 0x7f7f7f && history[0] == 0x7f7f7f);
    av_flags = RETRO_AV_ENABLE_VIDEO | RETRO_AV_ENABLE_AUDIO;
    retro_run();
    CHECK(first == 0xffffff);
}

static void poll_input(void) {}
static int16_t press(unsigned p, unsigned d, unsigned i, unsigned id)
{
    (void)p;
    (void)d;
    (void)i;
    return id == RETRO_DEVICE_ID_JOYPAD_B;
}
int main(void)
{
    static struct retro_vfs_interface fs;
    fs.open = open_ini;
    fs.close = close_ini;
    fs.read = read_ini;
    vfs = &fs;
    env = environment;
    video = present;
    batch = sound;
    poll = poll_input;
    input = press;
    preset_path("system", "roms/test.bin");
    cart = (uint8_t *)calloc(1, 16384);
    CHECK(cart);
    // Jump to self at $e000.
    bios[0] = 0x4c;
    bios[2] = 0xe0;
    bios[0xffd] = 0xe0;
    machine_cart(&cartridge, cart, 16384, bios, PLAIN);
    machine_power(&machine, &cartridge);
    if (SCREEN_COUNT == 2)
        machine_power(&machines[1], &cartridge);
    ini = "[palette]\r\nrgb0=000000\r\nrgb1=FFFFFF\r\nrgb2=101112\r\nrgb3=667788\r\n";
    retro_run();
    CHECK(first == 0 && machine.joy == 0xdf);
    strength = "medium";
    dirty = true;
    for (unsigned i = 0; i < 16384; i += 2)
        machine.vram[i] = 255;
    retro_run();
    CHECK(first == 0x7f7f7f);
    size_t size = retro_serialize_size();
    CHECK(size <= SCREEN_COUNT * 18000u);
    void *state = malloc(size);
    CHECK(state && retro_serialize(state, size));
    retro_run();
    CHECK(first == 0xbfbfbf);
    CHECK(retro_unserialize(state, size));
    retro_run();
    CHECK(first == 0xffffff);
    check_hidden_frames();
    check_hard_audio_mute(state, size);
    check_history_reset(state, size);
    check_runahead_history(state, size);
    // A declining environment callback can leave an arbitrary output value.
    av_supported = false;
    av_flags = RETRO_AV_ENABLE_HARD_DISABLE_AUDIO;
    unsigned calls = audio_calls;
    retro_run();
    CHECK(!duplicated && first == 0xefefef && audio_calls == calls + 1);
    const char *strengths[] = {"light", "medium", "strong"};
    for (unsigned i = 0; i < 3; ++i) {
        strength = strengths[i];
        dirty = true;
        memset(machine.vram, 0, sizeof(machine.vram));
        for (unsigned frame = 0; frame < 32; ++frame)
            retro_run();
        CHECK(first == 0);
        for (unsigned j = 0; j < 16384; j += 2)
            machine.vram[j] = 255;
        retro_run();
        CHECK(first > 0 && first < 0xffffff);
        for (unsigned frame = 1; frame < 32; ++frame)
            retro_run();
        CHECK(first == 0xffffff);
    }
    strength = "off";
    dirty = true;
    rgb565 = true;
    retro_run();
    CHECK(first == 0xffff);
    rgb565 = false;
    shared_ini = "[palette]\nrgb0=ABCDEF\nrgb1=abcdef\nrgb2=000000\nrgb3=ffffff";
    ini = "[palette]\nrgb0=000001\nrgb1=123456\nrgb2=000003\nrgb3=000004\n";
    dirty = true;
    retro_run();
    CHECK(first == 0x123456);
    ini = "[palette]\nrgb0=000001\nrgb1=bad!\n";
    dirty = true;
    retro_run();
    CHECK(first == 0xabcdef);
    ini = "";
    dirty = true;
    retro_run();
    CHECK(first == 0xabcdef);
    ini = NULL;
    dirty = true;
    retro_run();
    CHECK(first == 0xabcdef);
    shared_ini = "[palette]rgb0=000000\nrgb1=111111\nrgb2=222222\nrgb3=333333";
    dirty = true;
    retro_run();
    CHECK(first == 0x437a63);
    shared_ini = NULL;
    dirty = true;
    retro_run();
    CHECK(first == 0x437a63);

    // The top bits of the two bitplanes encode shades 0, 1, 2 and 3.
    for (unsigned i = 0; i < sizeof(machine.vram); i += 2) {
        machine.vram[i] = 0x55;
        machine.vram[i + 1] = 0x33;
    }
    shared_ini = "[palette]\nrgb0=111111\nrgb1=222222\nrgb2=333333\nrgb3=444444";
    static const struct {
        const char *id;
        uint32_t rgb[4];
    } expected[] = {
        {"gb_dmg", {0x578200, 0x317400, 0x005121, 0x00420c}},
        {"gb_pocket", {0xa7b19a, 0x86927c, 0x535f49, 0x2a3325}},
        {"sgb_1a", {0xf8e8c8, 0xd89048, 0xa82820, 0x301850}},
        {"game_com", {0xa7bf6b, 0x6f8f4f, 0x0f4f2f, 0x000000}},
        {"tv_link", {0x000000, 0x004855, 0x0091aa, 0xffffff}},
        {"tv_link_inverted", {0xffffff, 0x0091aa, 0x004855, 0x000000}},
    };
    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i) {
        selected = expected[i].id;
        dirty = true;
        retro_run();
        CHECK(!memcmp(first_four, expected[i].rgb, sizeof(first_four)));
    }
    retro_set_controller_port_device(0, RETRO_DEVICE_NONE);
    retro_run();
    CHECK(machine.joy == 255);
    ++bios_id;
    CHECK(!retro_unserialize(state, size));
    --bios_id;
    ++cart_id;
    CHECK(!retro_unserialize(state, size));
    --cart_id;
    free(state);
    retro_deinit();
    puts("Presentation, input and state tests passed");
    return 0;
}
