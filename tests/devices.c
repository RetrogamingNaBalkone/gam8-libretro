/* Redistributable diagnostic BIOS and program are generated here in RAM. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned traced_cycles;
static bool raw_cpu_cycle;
#define GAMATE_TRACE_CLOCK() ((void)(traced_cycles += !raw_cpu_cycle))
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

static void check_filter_tables(void)
{
    for (unsigned i = 0; i <= 4096; ++i) {
        double p = i / 4096.0;
        int32_t outer = (int32_t)((p - p * p * p) * (65536.0 / 6) + 0.5);
        CHECK(f0[i] == outer);
        int32_t inner = i <= 2048
                        ? (int32_t)((p + (p * p - p * p * p) * 0.5) * 65536 + 0.5)
                        : 65536 + outer + f0[4096 - i] - f1[4096 - i];
        CHECK(f1[i] == inner);
    }
}

static void reference_scanline(const machine_t *m, unsigned line, uint8_t *dst)
{
    unsigned x = m->scroll_x, y = line;
    if (m->lcd & 128) {
        memset(dst, 0, WIDTH);
        return;
    }
    if (m->scroll_y < 200) {
        y = (line + m->scroll_y) % 200;
        if ((m->lcd & 32) && line < 16) {
            x = 0;
            y = 208 + line;
        }
    } else if (m->scroll_y & 8) {
        y = 0;
    } else if (line <= (m->scroll_y & 7u)) {
        x = 0;
        y = 255 + line - (m->scroll_y & 7u);
    }
    for (unsigned i = 0; i < WIDTH; ++i, ++x) {
        unsigned offset = y * 64 + ((x & 255) >> 3) * 2;
        unsigned shift = 7 - (x & 7);
        unsigned a = (m->vram[offset] >> shift) & 1;
        unsigned b = (m->vram[offset + 1] >> shift) & 1;
        dst[i] = (uint8_t)((m->lcd & 16) ? b + 2 * a : a + 2 * b);
    }
}

static void check_scanlines(void)
{
    static machine_t fixture;
    static const uint8_t lcd[] = {0, 16, 32, 48, 64, 128};
    static const uint8_t scroll_y[] = {0, 10, 199, 200, 207, 208, 255};
    uint8_t expected[WIDTH], actual[WIDTH + 2];
    actual[0] = 0x5a;
    actual[WIDTH + 1] = 0xa5;
    uint32_t seed = 0xb2c7394du;
    for (unsigned i = 0; i < sizeof(fixture.vram); ++i) {
        seed = seed * 1664525u + 1013904223u;
        fixture.vram[i] = (uint8_t)(seed >> 24);
    }
    for (unsigned mode = 0; mode < sizeof(lcd); ++mode) {
        fixture.lcd = lcd[mode];
        for (unsigned page = 0; page < sizeof(scroll_y); ++page) {
            fixture.scroll_y = scroll_y[page];
            for (unsigned x = 0; x < 256; ++x) {
                fixture.scroll_x = (uint8_t)x;
                for (unsigned line = 0; line < HEIGHT; ++line) {
                    reference_scanline(&fixture, line, expected);
                    scanline(&fixture, line, actual + 1);
                    CHECK(!memcmp(expected, actual + 1, WIDTH));
                    CHECK(actual[0] == 0x5a && actual[WIDTH + 1] == 0xa5);
                }
            }
        }
    }
}

static void reference_cycle(machine_t *m, int16_t *pcm, size_t *samples)
{
    if (!--m->irq_timer) {
        m->irq_timer = 16384;
        m->irq_width = 10;
    }
    // Isolate the same CPU bus cycle from the scheduler for the timing oracle.
    raw_cpu_cycle = true;
    cpu_accesses(m, 1, m->irq_width != 0);
    raw_cpu_cycle = false;
    if (m->irq_width)
        --m->irq_width;
    m->sound_phase += AY_RATE;
    if (m->sound_phase >= CPU_HZ) {
        m->sound_phase -= CPU_HZ;
        source_sample(m);
    }
    m->audio_phase += SAMPLE_RATE;
    if (m->audio_phase >= CPU_HZ) {
        m->audio_phase -= CPU_HZ;
        output_sample(m, pcm + 2 * *samples);
        ++*samples;
    }
}

static void check_canonical_timing(const machine_t *expected, const machine_t *actual)
{
    CHECK(expected->irq_timer == actual->irq_timer && expected->irq_width == actual->irq_width);
    CHECK(expected->sound_phase == actual->sound_phase && expected->audio_phase == actual->audio_phase);
    CHECK(expected->filter_base == actual->filter_base && expected->filter_phase == actual->filter_phase &&
          expected->sound_head == actual->sound_head);
    CHECK(!memcmp(&expected->cpu, &actual->cpu, sizeof(actual->cpu)));
    CHECK(!memcmp(&expected->psg, &actual->psg, sizeof(actual->psg)));
    CHECK(!memcmp(expected->sound_ring, actual->sound_ring, sizeof(actual->sound_ring)));
    CHECK(!memcmp(expected->ram, actual->ram, sizeof(actual->ram)));
    CHECK(actual->countdown && actual->countdown == actual->event_span);
    CHECK(actual->irq_line == (actual->irq_width != 0));
}

static void check_event_countdown(void)
{
    enum { SLICE = 1000, TRIAL = 500000, PCM = 2 * (SLICE * SAMPLE_RATE / CPU_HZ + 1) };
    static const uint8_t firmware[4096] = {
        0x58, 0xa9, 0x0c, 0x8d, 0x08, 0x40, 0xe6, 0x30, 0x4c, 0x01, 0xe0,
        [0x100] = 0xa5, 0x30, 0x8d, 0x08, 0x40, 0xe6, 0x31, 0x40,
        [0xffd] = 0xe0, [0xfff] = 0xe1,
    };
    static machine_t expected, actual;
    static cart_t fixture;
    machine_cart(&fixture, NULL, 0, firmware, PLAIN);
    uint32_t seed = 0x854ce391u;
    unsigned trace_start = traced_cycles;
    for (unsigned trial = 0; trial < 2; ++trial) {
        machine_power(&expected, &fixture);
        expected.irq_timer = trial ? 0 : 2;
        expected.irq_width = trial ? UINT8_MAX : 2;
        expected.sound_phase = CPU_HZ - 2 * AY_RATE;
        expected.audio_phase = CPU_HZ - 2 * SAMPLE_RATE;
        actual = expected;
        machine_rebuild_timing(&actual);

        for (unsigned elapsed = 0; elapsed < TRIAL;) {
            seed = seed * 1664525u + 1013904223u;
            unsigned ticks = elapsed < 2 ? 1 : seed % SLICE + 1;
            if (ticks > TRIAL - elapsed)
                ticks = TRIAL - elapsed;
            int16_t expected_pcm[PCM], actual_pcm[PCM];
            size_t expected_samples = 0;
            run_t output = {actual_pcm, 0};
            for (unsigned i = 0; i < ticks; ++i)
                reference_cycle(&expected, expected_pcm, &expected_samples);
            cpu_run(&actual, ticks, &output);
            if (elapsed == 0) {
                // Reset after one idle tick while the candidate is still lazy.
                machine_reset(&expected);
                machine_reset(&actual);
            }
            machine_sync(&actual);
            check_canonical_timing(&expected, &actual);
            CHECK(expected_samples == output.samples &&
                  !memcmp(expected_pcm, actual_pcm, output.samples * 2 * sizeof(*actual_pcm)));
            elapsed += ticks;
        }
    }
    CHECK(traced_cycles - trace_start == 2 * TRIAL);
}

static void check_cart_context(void)
{
    static const uint8_t plain_rom[16384] = {[0] = 0x3c};
    static const uint8_t multi_rom[65536] = {[0x4000] = 0x56, [0x8000] = 0x9a};
    static uint8_t firmware[2][4096], expected_video[2][WIDTH * HEIGHT], video[WIDTH * HEIGHT];
    static int16_t expected_audio[2][1600], audio[1600];
    static machine_t reference, endpoints[2];
    static cart_t fixtures[2];
    const uint8_t program[] = {
        0xa9, 0x00, 0x85, 0x10,             // Store a BIOS-specific byte.
        0xa9, 0x02, 0x8d, 0x00, 0x80,       // Select lower bank 2.
        0xa9, 0x01, 0x8d, 0x00, 0xc0,       // Select upper bank 1.
        0xad, 0x00, 0x60, 0x85, 0x11,       // Read lower cartridge data.
        0x8d, 0x07, 0x50,                   // Write it to VRAM.
        0xad, 0x00, 0xa0, 0x85, 0x12,       // Read upper cartridge data.
        0x4c, 0x04, 0xe0,
    };
    const uint8_t expected_ram[2][3] = {{0x12, 0x3c, 0x3c}, {0x34, 0x9a, 0x56}};
    for (unsigned i = 0; i < 2; ++i) {
        memcpy(firmware[i], program, sizeof(program));
        firmware[i][1] = expected_ram[i][0];
        firmware[i][0xffd] = 0xe0;
    }
    machine_cart(&fixtures[0], plain_rom, sizeof(plain_rom), firmware[0], PLAIN);
    machine_cart(&fixtures[1], multi_rom, sizeof(multi_rom), firmware[1], MULTI);

    size_t expected_samples[2];
    for (unsigned i = 0; i < 2; ++i) {
        machine_power(&reference, &fixtures[i]);
        reference.unlocked = 1;
        for (unsigned frame = 0; frame < 3; ++frame)
            expected_samples[i] = machine_frame(&reference, expected_video[i], expected_audio[i]);
        CHECK(!memcmp(reference.ram + 0x10, expected_ram[i], sizeof(expected_ram[i])));
        machine_power(&endpoints[i], &fixtures[i]);
        endpoints[i].unlocked = 1;
    }
    for (unsigned frame = 0; frame < 3; ++frame) {
        for (unsigned i = 0; i < 2; ++i) {
            size_t samples = machine_frame(&endpoints[i], video, audio);
            if (frame == 2) {
                CHECK(samples == expected_samples[i]);
                CHECK(!memcmp(video, expected_video[i], sizeof(video)));
                CHECK(!memcmp(audio, expected_audio[i], samples * 2 * sizeof(*audio)));
            }
        }
    }
    for (unsigned i = 0; i < 2; ++i) {
        CHECK(!memcmp(endpoints[i].ram + 0x10, expected_ram[i], sizeof(expected_ram[i])));
        machine_reset(&endpoints[i]);
        CHECK(endpoints[i].cart == &fixtures[i] && read_bus(&endpoints[i], 0xe001) == expected_ram[i][0]);
    }
}

static void check_link(void)
{
    static uint8_t firmware[4096], screens[2][WIDTH * HEIGHT];
    static int16_t pcm[2][1600];
    static machine_t peers[2];
    static cart_t fixture;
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
    machine_cart(&fixture, NULL, 0, firmware, PLAIN);
    machine_power(&peers[0], &fixture);
    machine_power(&peers[1], &fixture);
    peers[0].joy = 0x35;
    peers[1].joy = 0xa6;
    CHECK(machine_linked_frame(peers, video, audio) == 789);
    CHECK(peers[0].ram[0x30] == 0xa6 && peers[1].ram[0x30] == 0x35);
    CHECK(!peers[0].cable && !peers[1].cable);
    machine_power(&peers[0], &fixture);
    CHECK(machine_frame(&peers[0], video[0], audio[0]) == 789);
    CHECK(peers[0].ram[0x30] == 255 && !peers[0].link_clocks);
}

int main(void)
{
    static uint8_t firmware_image[4096], image[65536], pixels[WIDTH * HEIGHT];
    static int16_t samples[1600];
    static machine_t m;
    static cart_t fixture;
    check_crc32();
    check_resample_scale();
    check_filter_tables();
    check_scanlines();
    check_event_countdown();
    check_cart_context();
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
    machine_cart(&fixture, image, sizeof(image), firmware_image, MULTI);
    machine_power(&m, &fixture);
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
