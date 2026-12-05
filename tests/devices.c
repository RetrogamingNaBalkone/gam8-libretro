/* Redistributable diagnostic BIOS and program are generated here in RAM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/machine.c"
#define CHECK(x)                                                                                   \
    do {                                                                                           \
        if (!(x)) {                                                                                \
            fprintf(stderr, "line %d: %s\n", __LINE__, #x);                                        \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)

static uint32_t reference_crc32(const uint8_t *p, size_t size)
{
    uint32_t crc = ~0u;
    while (size--) {
        crc ^= *p++;
        for (unsigned b = 0; b < 8; ++b)
            crc = (crc >> 1) ^ ((0u - (crc & 1u)) & 0xedb88320u);
    }
    return ~crc;
}

static void check_crc32(void)
{
    const size_t lengths[] = {0, 1, 7, 8, 9, 4096};
    uint8_t bytes[4096 + 7];
    uint32_t seed = 0xa2d3e6f9u;
    for (size_t i = 0; i < sizeof(bytes); ++i) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        bytes[i] = (uint8_t)seed;
    }
    for (size_t offset = 0; offset < 8; ++offset)
        for (size_t i = 0; i < sizeof(lengths) / sizeof(*lengths); ++i)
            CHECK(gamate_crc32(bytes + offset, lengths[i]) ==
                  reference_crc32(bytes + offset, lengths[i]));
    CHECK(gamate_crc32(NULL, 0) == 0);
    CHECK(gamate_crc32("123456789", 9) == 0xcbf43926u);
}

static void check_resample_scale(void)
{
    const int64_t limit = INT64_C(1) << 34;
    const int64_t divisor = 196608;
    const int64_t edges[] = {0, 1, divisor - 1, divisor, divisor + 1, limit};
    for (size_t i = 0; i < sizeof(edges) / sizeof(*edges); ++i) {
        int64_t sum = edges[i];
        CHECK(resample_scale(sum) == sum / divisor);
        CHECK(resample_scale(-sum) == -sum / divisor);
    }
    for (int64_t quotient = -limit / divisor; quotient <= limit / divisor; ++quotient)
        CHECK(resample_scale(quotient * divisor) == quotient);
    uint64_t seed = UINT64_C(0xe713baf02c485d69);
    for (unsigned i = 0; i < 1000000; ++i) {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        int64_t sum = (int64_t)(seed & ((UINT64_C(1) << 35) - 1)) - limit;
        CHECK(resample_scale(sum) == sum / divisor);
    }
}

static void check_link(void)
{
    static uint8_t firmware[4096], screens[2][WIDTH * HEIGHT];
    static int16_t pcm[2][1600];
    static machine_t peers[2];
    uint8_t *video[2] = {screens[0], screens[1]};
    int16_t *audio[2] = {pcm[0], pcm[1]};
    /* Send the joypad value with eight clocks, then wait with IRQ masked. */
    const uint8_t program[] = {
        0x78, 0xad, 0x00, 0x44, 0x8d, 0x00, 0x44, 0xa2, 0x08,
        0xad, 0x00, 0x4c, 0xca, 0xd0, 0xfa, 0x4c, 0x0f, 0xe0
    };
    /* Read the byte in the NMI handler and store it in RAM. */
    const uint8_t nmi[] = {0xad, 0x00, 0x48, 0x85, 0x30, 0x40};
    memcpy(firmware, program, sizeof(program));
    memcpy(firmware + 0x100, nmi, sizeof(nmi));
    firmware[0xffb] = 0xe1;
    firmware[0xffd] = 0xe0;
    machine_cart(NULL, 0, firmware, PLAIN);
    machine_power(&peers[0]);
    machine_power(&peers[1]);
    peers[0].joy = 0x35;
    peers[1].joy = 0xa6;
    CHECK(machine_linked_frame(peers, video, audio) == 789);
    CHECK(peers[0].ram[0x30] == 0xa6 && peers[1].ram[0x30] == 0x35);
    machine_power(&peers[0]);
    CHECK(machine_frame(&peers[0], video[0], audio[0]) == 789);
    CHECK(peers[0].ram[0x30] == 255 && !peers[0].link_clocks);
}

int main(void)
{
    static uint8_t firmware_image[4096], image[65536], pixels[WIDTH * HEIGHT];
    static int16_t samples[1600];
    static machine_t m;
    check_crc32();
    check_resample_scale();
    for (size_t size = 16384; size <= 524288; size *= 2) {
        CHECK(machine_cart_size_supported(size));
        CHECK(!machine_cart_size_supported(size - 1));
        CHECK(!machine_cart_size_supported(size + 1));
    }
    CHECK(!machine_cart_size_supported(0) && !machine_cart_size_supported(8192) &&
          !machine_cart_size_supported(1048576));
    CHECK(machine_board(0x10e81571, 131072, false) == MULTI);
    CHECK(machine_board(0x1c2921df, 131072, true) == BANKED);
    CHECK(machine_board(0, 131072, false) == BANKED);
    CHECK(machine_board(0, 131072, true) == MULTI);
    CHECK(machine_board(0, 32768, true) == PLAIN);
    CHECK(machine_board(0, 65536, true) == BANKED);
    /* LDA #$42; STA $1c00; INC $00; JMP $e007 */
    const uint8_t program[] = {0xa9, 0x42, 0x8d, 0, 0x1c, 0xe6, 0, 0x4c, 7, 0xe0};
    memcpy(firmware_image, program, sizeof(program));
    firmware_image[0xffd] = 0xe0;
    machine_cart(image, sizeof(image), firmware_image, MULTI);
    machine_power(&m);
    CHECK(machine_frame(&m, pixels, samples) == 789 && read_bus(&m, 0) == 0x43);
    CHECK(read_bus(&m, 0x5a00) == 1 && read_bus(&m, 0x5800) == 0 && read_bus(&m, 0x5a00) == 3);
    for (const char *p = "BIT CORPORATION"; *p; ++p) {
        for (int bit = 7; bit >= 0; --bit)
            write_bus(&m, 0x6000, ((*p >> bit) & 1) << 2);
        write_bus(&m, 0x6000, 0);
    }
    unsigned reply = 0;
    for (unsigned i = 0; i < 8; ++i)
        reply = (reply << 1) | (read_bus(&m, 0x6000) >> 1);
    CHECK(reply == 0x47 && m.unlocked);
    image[0x4000] = 81;
    image[0x8000] = 82;
    write_bus(&m, 0x8000, 1);
    write_bus(&m, 0xc000, 2);
    CHECK(read_bus(&m, 0x6000) == 81 && read_bus(&m, 0xa000) == 82);
    write_bus(&m, 0x53fb, 0);
    write_bus(&m, 0x5004, 0);
    write_bus(&m, 0x5005, 0);
    write_bus(&m, 0x5007, 128);
    scanline(&m, 0, pixels);
    CHECK(pixels[0] == 1 && !pixels[1]);
    write_bus(&m, 0x5001, 16);
    scanline(&m, 0, pixels);
    CHECK(pixels[0] == 2);
    write_bus(&m, 0x5001, 128);
    scanline(&m, 0, pixels);
    CHECK(!pixels[0]);
    write_bus(&m, 0x5001, 64);
    write_bus(&m, 0x5004, 0);
    write_bus(&m, 0x5005, 0);
    CHECK(read_bus(&m, 0x5006) == 128 && m.cursor == 32);
    write_bus(&m, 0x4007, 63);
    write_bus(&m, 0x4008, 15);
    psg_tick(&m.psg);
    CHECK(m.psg.output[0] > m.psg.output[1]);
    write_bus(&m, 0x4008, 0);
    write_bus(&m, 0x4009, 15);
    psg_tick(&m.psg);
    CHECK(m.psg.output[1] > m.psg.output[0]);
    machine_reset(&m);
    CHECK(!m.unlocked && m.ram[0] == 0x43 && m.cursor == 0);
    check_link();
    puts("Device diagnostics passed");
    return 0;
}
