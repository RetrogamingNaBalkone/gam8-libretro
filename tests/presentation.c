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
    CHECK(w == 160 && h == 150);
    if (rgb565) {
        CHECK(pitch == 320);
        first = *(const uint16_t *)p;
    } else {
        CHECK(pitch == 640);
        first = *(const uint32_t *)p;
        memcpy(first_four, p, sizeof(first_four));
    }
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
    poll = poll_input;
    input = press;
    preset_path("system", "roms/test.bin");
    cart = (uint8_t *)calloc(1, 16384);
    CHECK(cart);
    // Jump to self at $e000.
    bios[0] = 0x4c;
    bios[2] = 0xe0;
    bios[0xffd] = 0xe0;
    machine_cart(cart, 16384, bios, PLAIN);
    machine_power(&machine);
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
    void *state = malloc(size);
    CHECK(state && retro_serialize(state, size));
    retro_run();
    CHECK(first == 0xbfbfbf);
    CHECK(retro_unserialize(state, size));
    retro_run();
    CHECK(first == 0xbfbfbf);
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
