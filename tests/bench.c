/* Standalone benchmark. Build with: zig cc -std=c11 -O2 tests/bench.c src/psg.c -o gam8_bench.exe */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif

#include "../src/machine.h"

static double tick_us;

static void fail(const char *message)
{
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static void init_timer(void)
{
#ifdef _WIN32
    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart < 1000000)
        fail("No high-resolution performance counter available.");
    tick_us = 1000000.0 / frequency.QuadPart;
#else
    struct timespec resolution;
    if (clock_getres(CLOCK_MONOTONIC, &resolution) || resolution.tv_sec || resolution.tv_nsec > 1000)
        fail("No high-resolution monotonic clock available.");
    tick_us = 0.001;
#endif
}

static uint64_t ticks(void)
{
#ifdef _WIN32
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (uint64_t)counter.QuadPart;
#else
    struct timespec counter;
    if (clock_gettime(CLOCK_MONOTONIC, &counter))
        fail("Could not read the monotonic clock.");
    return (uint64_t)counter.tv_sec * 1000000000 + counter.tv_nsec;
#endif
}

static uint64_t presentation_start, presentation_ticks;
#define GAMATE_BENCH_VIDEO_BEGIN() (presentation_start = ticks())
#define GAMATE_BENCH_VIDEO_END() (presentation_ticks += ticks() - presentation_start)
#include "../src/core.c"
#include "../src/machine.c"

enum { RUNS = 5, WARMUP = 120, CRC_BYTES = 114000 };
typedef double timings_t[RUNS];

static int compare_timings(const void *a, const void *b)
{
    double left = *(const double *)a, right = *(const double *)b;
    return (left > right) - (left < right);
}

static double median(timings_t values)
{
    qsort(values, RUNS, sizeof(*values), compare_timings);
    return values[RUNS / 2];
}

static unsigned parse_frames(const char *text)
{
    char *end;
    errno = 0;
    unsigned long count = strtoul(text, &end, 10);
    if (*text < '0' || *text > '9' || errno || *end || !count || count > UINT_MAX - WARMUP)
        fail("FRAMES must be a positive integer.");
    return (unsigned)count;
}

static void synthetic_power(machine_t *endpoint, const cart_t *fixture)
{
    machine_power(endpoint, fixture);
    // The test BIOS starts in the cartridge read loop without an unlock exchange.
    endpoint->unlocked = 1;
}

// Indirect calls keep the compiler from collapsing repeated operations on a fixed snapshot.
static void (*volatile raster_line)(const machine_t *, unsigned, uint8_t *) = scanline;
static size_t (*volatile emulate_frame)(machine_t *, uint8_t *, int16_t *) = machine_frame;
static size_t (*volatile emulate_pair)(machine_t *, uint8_t **, int16_t **) = machine_linked_frame;
static uint32_t (*volatile calculate_crc)(const void *, size_t) = gamate_crc32;
static uint32_t volatile crc_sink;
static psg_t volatile psg_sink;

static void consume_psg(const psg_t *state) { psg_sink = *state; }
static void (*volatile consume_psg_state)(const psg_t *) = consume_psg;

static double bench_raster(const machine_t *endpoint, uint8_t *pixels, unsigned frames)
{
    void (*raster)(const machine_t *, unsigned, uint8_t *) = raster_line;
    uint64_t start = ticks();
    for (unsigned frame = 0; frame < frames; ++frame)
        for (unsigned line = 0; line < HEIGHT; ++line)
            raster(endpoint, line, pixels + line * WIDTH);
    return (ticks() - start) * tick_us / frames;
}

static double bench_crc(unsigned frames)
{
    static uint8_t buffer[CRC_BYTES];
    uint32_t (*checksum)(const void *, size_t) = calculate_crc;
    uint64_t start = ticks();
    for (unsigned frame = 0; frame < frames; ++frame)
        crc_sink = checksum(buffer, sizeof(buffer));
    return (ticks() - start) * tick_us / frames;
}

static double bench_psg(unsigned frames)
{
    psg_t psg = {0};
    psg.rng = 1;
    psg_write(&psg, 13, 0);
    // Round AY ticks per frame to the nearest integer at 60.8093 Hz.
    const unsigned steps = (unsigned)(AY_RATE / 60.8093 + 0.5);
    void (*consume)(const psg_t *) = consume_psg_state;
    uint64_t start = ticks();
    for (unsigned frame = 0; frame < frames; ++frame) {
        for (unsigned step = 0; step < steps; ++step)
            psg_tick(&psg);
        consume(&psg);
    }
    return (ticks() - start) * tick_us / frames;
}

static void bench_synthetic(unsigned frames)
{
    static const uint8_t synthetic_bios[4096] = {
        0x8d, 0x07, 0x50, 0xe8, 0xbd, 0x00, 0x60, 0x4c, 0x00, 0xe0,
        [0xffc] = 0x00, [0xffd] = 0xe0, [0xffe] = 0x00, [0xfff] = 0xe0,
    };
    static const uint8_t synthetic_cart[32768];
    static machine_t pair[2];
    static uint8_t pixels[2][WIDTH * HEIGHT];
    static int16_t samples[2][1600];
    uint8_t *screens[2] = {pixels[0], pixels[1]};
    int16_t *sound[2] = {samples[0], samples[1]};
    size_t (*single_frame)(machine_t *, uint8_t *, int16_t *) = emulate_frame;
    size_t (*linked_frame)(machine_t *, uint8_t **, int16_t **) = emulate_pair;
    timings_t single, linked, raster, psg, crc;
    static cart_t fixture;
    machine_cart(&fixture, synthetic_cart, sizeof(synthetic_cart), synthetic_bios, PLAIN);
    for (unsigned run = 0; run < RUNS; ++run) {
        synthetic_power(&pair[0], &fixture);
        for (unsigned frame = 0; frame < WARMUP; ++frame)
            single_frame(&pair[0], screens[0], sound[0]);
        uint64_t start = ticks();
        for (unsigned frame = 0; frame < frames; ++frame)
            single_frame(&pair[0], screens[0], sound[0]);
        single[run] = (ticks() - start) * tick_us / frames;
        raster[run] = bench_raster(&pair[0], screens[0], frames);
        psg[run] = bench_psg(frames);
        crc[run] = bench_crc(frames);

        synthetic_power(&pair[0], &fixture);
        synthetic_power(&pair[1], &fixture);
        for (unsigned frame = 0; frame < WARMUP; ++frame)
            linked_frame(pair, screens, sound);
        start = ticks();
        for (unsigned frame = 0; frame < frames; ++frame)
            linked_frame(pair, screens, sound);
        linked[run] = (ticks() - start) * tick_us / frames;
    }

    printf("{\"mode\":\"synthetic\",\"frames\":%u,\"machine_frame_us\":%.3f,"
           "\"scanline_us\":%.3f,\"psg_tick_us\":%.3f,\"crc32_114kb_us\":%.3f,"
           "\"machine_linked_frame_us\":%.3f}\n",
           frames, median(single), median(raster), median(psg), median(crc), median(linked));
}

static const char *system_dir, *bios_option, *ghost_option;
static enum retro_pixel_format pixel_format;
static unsigned input_frame;

static bool bench_environment(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
        *(const char **)data = system_dir;
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE: {
        struct retro_variable *var = data;
        if (!strcmp(var->key, "gamate_bios"))
            var->value = bios_option;
        else if (!strcmp(var->key, "gamate_ghost"))
            var->value = ghost_option;
        else
            return false;
        return true;
    }
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        return *(enum retro_pixel_format *)data == pixel_format;
    default:
        return false;
    }
}

static void discard_video(const void *data, unsigned width, unsigned height, size_t pitch)
{
    (void)data;
    (void)width;
    (void)height;
    (void)pitch;
}

static size_t discard_audio(const int16_t *data, size_t samples)
{
    (void)data;
    return samples;
}

// Keep video and PCM generation observable even when the callbacks are compiled with LTO.
static retro_video_refresh_t volatile video_output = discard_video;
static retro_audio_sample_batch_t volatile audio_output = discard_audio;
static bool (*volatile save_state)(void *, size_t) = retro_serialize;
static bool (*volatile load_state)(const void *, size_t) = retro_unserialize;

static void poll_input(void) {}

static int16_t bench_input(unsigned port, unsigned device, unsigned index, unsigned id)
{
    (void)port;
    (void)device;
    (void)index;
    return (id == RETRO_DEVICE_ID_JOYPAD_START && input_frame > 780 && input_frame <= 786) ||
           (id == RETRO_DEVICE_ID_JOYPAD_A && input_frame > 810 && input_frame <= 816);
}

static void bench_state(unsigned frames, double *save, double *load)
{
    size_t size = retro_serialize_size();
    void *state = malloc(size);
    if (!state)
        fail("Could not allocate a state buffer.");
    bool (*serialize)(void *, size_t) = save_state;
    bool (*unserialize)(const void *, size_t) = load_state;
    uint64_t start = ticks();
    for (unsigned i = 0; i < frames; ++i)
        if (!serialize(state, size))
            fail("Could not serialize state.");
    *save = (ticks() - start) * tick_us / frames;
    start = ticks();
    for (unsigned i = 0; i < frames; ++i)
        if (!unserialize(state, size))
            fail("Could not unserialize state.");
    *load = (ticks() - start) * tick_us / frames;
    free(state);
}

static void *read_rom(const char *path, size_t *size)
{
    FILE *file = fopen(path, "rb");
    if (!file || fseek(file, 0, SEEK_END))
        fail("Could not open ROM.");
    long length = ftell(file);
    if (length < 0 || !machine_cart_size_supported((size_t)length) || fseek(file, 0, SEEK_SET))
        fail("Invalid or unsupported ROM.");
    *size = (size_t)length;
    void *data = malloc(*size);
    if (!data || fread(data, 1, *size, file) != *size)
        fail("Could not read ROM.");
    fclose(file);
    return data;
}

static void bench_rom(const char *path, unsigned frames)
{
    static const struct {
        enum retro_pixel_format format;
        const char *name, *ghost;
    } modes[] = {
        {RETRO_PIXEL_FORMAT_XRGB8888, "xrgb8888_off", "off"},
        {RETRO_PIXEL_FORMAT_XRGB8888, "xrgb8888_medium", "medium"},
        {RETRO_PIXEL_FORMAT_RGB565, "rgb565_off", "off"},
        {RETRO_PIXEL_FORMAT_RGB565, "rgb565_medium", "medium"},
    };
    struct retro_game_info game = {path, NULL, 0, NULL};
    void *data = read_rom(path, &game.size);
    game.data = data;
    retro_set_environment(bench_environment);
    retro_set_video_refresh(video_output);
    retro_set_audio_sample_batch(audio_output);
    retro_set_input_poll(poll_input);
    retro_set_input_state(bench_input);
    retro_init();

    timings_t present[sizeof(modes) / sizeof(*modes)], total[sizeof(modes) / sizeof(*modes)];
    timings_t save, load;
    for (unsigned run = 0; run < RUNS; ++run) {
        for (unsigned i = 0; i < sizeof(modes) / sizeof(*modes); ++i) {
            pixel_format = modes[i].format;
            ghost_option = modes[i].ghost;
            if (!retro_load_game(&game))
                fail("Could not load ROM with the selected BIOS and video format.");
            for (input_frame = 1; input_frame <= WARMUP; ++input_frame)
                retro_run();
            presentation_ticks = 0;
            uint64_t start = ticks();
            for (unsigned frame = 0; frame < frames; ++frame, ++input_frame)
                retro_run();
            total[i][run] = (ticks() - start) * tick_us / frames;
            present[i][run] = presentation_ticks * tick_us / frames;
            if (i == 0)
                bench_state(frames, &save[run], &load[run]);
            retro_unload_game();
        }
    }
    retro_deinit();
    free(data);

    printf("{\"mode\":\"rom\",\"bios\":\"%s\",\"frames\":%u", bios_option, frames);
    for (unsigned i = 0; i < sizeof(modes) / sizeof(*modes); ++i)
        printf(",\"presentation_%s_us\":%.3f,\"retro_run_%s_us\":%.3f",
               modes[i].name, median(present[i]), modes[i].name, median(total[i]));
    printf(",\"retro_serialize_us\":%.3f,\"retro_unserialize_us\":%.3f}\n", median(save), median(load));
}

int main(int argc, char **argv)
{
    init_timer();
    if (argc == 3 && !strcmp(argv[1], "--synthetic")) {
        bench_synthetic(parse_frames(argv[2]));
        return EXIT_SUCCESS;
    }
    if (argc == 5 && (!strcmp(argv[2], "umc") || !strcmp(argv[2], "bit"))) {
        system_dir = argv[1];
        bios_option = argv[2];
        bench_rom(argv[3], parse_frames(argv[4]));
        return EXIT_SUCCESS;
    }
    fprintf(stderr, "Usage: gam8_bench --synthetic FRAMES\n"
                    "       gam8_bench SYSTEM umc|bit ROM FRAMES\n");
    return 2;
}
