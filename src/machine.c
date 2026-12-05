// SPDX-License-Identifier: GPL-2.0-or-later
// Adapted from MAME's Bit Corp Gamate driver and devices. See NOTICE.

#include "machine.h"
#include <string.h>

#if defined(_MSC_VER)
#define GAM8_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define GAM8_NOINLINE __attribute__((noinline))
#else
#define GAM8_NOINLINE
#endif

enum { F_C = 1, F_Z = 2, F_I = 4, F_D = 8, F_B = 16, F_E = 32, F_V = 64, F_N = 128 };
static uint8_t read_bus(machine_t *m, uint16_t addr);
static void write_bus(machine_t *m, uint16_t addr, uint8_t data);
static uint16_t set_h(uint16_t base, uint8_t val) { return (base & 255) | ((unsigned)val << 8); }
static uint16_t set_l(uint16_t base, uint8_t val) { return (base & 0xff00) | val; }
static bool page_changing(uint16_t base, int delta) { return ((base + delta) ^ base) & 0xff00; }
#include "cpu_alu.inc"
#include "resample.inc"

#ifndef GAMATE_TRACE_CLOCK
#define GAMATE_TRACE_CLOCK() ((void)0)
#endif
#ifdef GAMATE_TRACE_INSTRUCTION
#define TRACE_MICRO(next) (c->micro = (next))
#define TRACE_PREFETCH() GAMATE_TRACE_INSTRUCTION(m)
#else
#define TRACE_MICRO(next) ((void)0)
#define TRACE_PREFETCH() ((void)0)
#endif

#define ACCESS_BEGIN()                                                                             \
    do {                                                                                           \
        if (m->countdown)                                                                           \
            GAMATE_TRACE_CLOCK();                                                                  \
    } while (0)

// The cycle budget lives in the machine, not in a local: with a local, clang
// splits it across the ~1000 resume points of cpu_accesses and spills dozens
// of copies to the stack on every instruction, which in-order ARM cores pay for.
#define ACCESS_END(next)                                                                           \
    do {                                                                                           \
        if (!--m->budget) {                                                                        \
            c->micro = (next);                                                                      \
            return;                                                                                \
        }                                                                                          \
    } while (0)

#include "cpu_ops.inc"

// Run exactly `cycles` bus cycles at a constant IRQ level.
static void cpu_cycles(machine_t *m, unsigned cycles, bool irq)
{
    m->budget = cycles;
    cpu_accesses(m, cycles, irq);
}
#undef ACCESS_BEGIN
#undef ACCESS_END
#undef TRACE_MICRO
#undef TRACE_PREFETCH

bool machine_cpu_valid(const cpu_t *c) { return c->micro < CPU_MICRO_COUNT; }

#include "crc_table.inc"

uint32_t gamate_crc32(const void *bytes, size_t size)
{
    const uint8_t *p = (const uint8_t *)bytes;
    uint32_t crc = ~0u;
    while (size >= 8) {
        uint32_t first = p[0] | ((uint32_t)p[1] << 8) |
                         ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
        first ^= crc;
        crc = crc_table[7][first & 0xff] ^ crc_table[6][(first >> 8) & 0xff] ^
              crc_table[5][(first >> 16) & 0xff] ^ crc_table[4][first >> 24] ^
              crc_table[3][p[4]] ^ crc_table[2][p[5]] ^ crc_table[1][p[6]] ^ crc_table[0][p[7]];
        p += 8;
        size -= 8;
    }
    while (size--)
        crc = (crc >> 8) ^ crc_table[0][(crc ^ *p++) & 0xff];
    return ~crc;
}

bool machine_cart_size_supported(size_t size)
{
    return size >= 0x4000 && size <= 0x80000 && (size & (size - 1)) == 0;
}

enum board machine_board(uint32_t crc, size_t size, bool use_multicart)
{
    static const struct {
        uint32_t crc, size;
        enum board type;
    } records[] = {
#include "boards.inc"
    };
    for (size_t i = 0; i < sizeof(records) / sizeof(records[0]); ++i)
        if (records[i].crc == crc && records[i].size == size)
            return records[i].type;
    if (size == 0x20000 && use_multicart)
        return MULTI;
    return size <= 0x8000 ? PLAIN : BANKED;
}

void machine_cart(cart_t *cart, const uint8_t *rom, size_t size, const uint8_t *bios, enum board type)
{
    *cart = (cart_t){rom, bios, size ? size - 1 : 0, type};
}

void machine_rebuild_timing(machine_t *m)
{
    unsigned next = (CPU_HZ - m->sound_phase + AY_RATE - 1) / AY_RATE;
    unsigned audio = (CPU_HZ - m->audio_phase + SAMPLE_RATE - 1) / SAMPLE_RATE;
    // The 16-bit pre-decrement wraps zero to UINT16_MAX before its next IRQ.
    unsigned timer = m->irq_timer ? m->irq_timer : UINT16_MAX + 1u;
    if (audio < next)
        next = audio;
    if (timer < next)
        next = timer;
    if (m->irq_width && m->irq_width < next)
        next = m->irq_width;
    m->event_span = m->countdown = (uint8_t)next;
    m->irq_line = m->irq_width != 0;
}

static void advance_idle_clocks(machine_t *m, unsigned cycles)
{
    m->irq_timer = (uint16_t)(m->irq_timer - cycles);
    if (m->irq_width)
        m->irq_width -= cycles;
    m->sound_phase += cycles * AY_RATE;
    m->audio_phase += cycles * SAMPLE_RATE;
}

void machine_sync(machine_t *m)
{
    unsigned elapsed = m->event_span - m->countdown;
    if (elapsed) {
        advance_idle_clocks(m, elapsed);
        m->event_span = m->countdown;
    }
}

void machine_reset(machine_t *m)
{
    machine_sync(m);
    m->available = m->bank = m->multibank = 0;
    m->prot_bit = m->prot_byte = m->prot_seq = m->failed = m->replying = m->unlocked = 0;
    m->lcd = m->cursor = m->scroll_x = m->plane = 0;
    m->scroll_y = 10;
    memset(&m->psg, 0, sizeof(m->psg));
    m->psg.rng = 1;
    psg_write(&m->psg, 13, 0);
    m->cpu.micro = CPU_RESET;
    m->cpu.irq_taken = m->cpu.irq_sampled = m->cpu.nmi_pending = 0;
    m->link_out = m->link_in = m->link_clocks = m->link_ready = 0;
    machine_rebuild_timing(m);
}

void machine_power(machine_t *m, const cart_t *cart)
{
    memset(m, 0, sizeof(*m));
    m->cart = cart;
    memset(m->ram, 255, sizeof(m->ram));
    // MAME renders every source sample whose start precedes a register write.
    m->sound_phase = CPU_HZ - 1;
    m->cpu.P = 0x36;
    m->cpu.X = 0x80;
    m->cpu.SP = 0x100;
    m->joy = 255;
    m->irq_timer = 1001;
    machine_reset(m);
}

static uint8_t cartridge_read(machine_t *m, uint16_t addr)
{
    if (!m->unlocked) {
        if (!m->replying)
            return 0;
        unsigned bit = (0x47 >> (7 - m->prot_bit)) & 1;
        if (++m->prot_bit == 8) {
            m->unlocked = 1;
            m->prot_bit = 0;
        }
        return (uint8_t)(bit << 1);
    }
    unsigned offset = addr - 0x6000;
    const cart_t *cart = m->cart;
    if (cart->type != PLAIN) {
        unsigned bank = offset >= 0x4000 ? m->bank : m->multibank;
        offset = bank * 0x4000 + (offset & 0x3fff);
    }
    return cart->rom[offset & cart->mask];
}

static void cartridge_write(machine_t *m, uint16_t addr, uint8_t data)
{
    if (m->unlocked) {
        if (m->cart->type != PLAIN && addr == 0xc000)
            m->bank = data;
        if (m->cart->type == MULTI && addr == 0x8000)
            m->multibank = data;
    } else if (!m->replying && !m->failed) {
        static const char key[] = "BIT CORPORATION";
        if (m->prot_bit < 8) {
            m->prot_byte |= ((data >> 2) & 1) << (7 - m->prot_bit++);
        } else {
            m->failed = m->prot_byte != key[m->prot_seq++];
            m->prot_bit = m->prot_byte = 0;
            m->replying = !m->failed && m->prot_seq == sizeof(key) - 1;
        }
    }
}

static unsigned vram_port(machine_t *m)
{
    unsigned offset = 2u * m->cursor + m->plane;
    m->cursor = (m->cursor + ((m->lcd & 64) ? 32 : 1)) & 8191;
    return offset;
}

static uint8_t read_bus(machine_t *m, uint16_t addr)
{
    if (addr < 0x2000)
        return m->ram[addr & 1023];
    if (addr >= 0xe000)
        return m->cart->bios[addr & 4095];
    if (addr >= 0x6000)
        return cartridge_read(m, addr);
    switch (addr >> 10) {
    case 0x10:
        return m->psg.reg[addr & 15];
    case 0x11:
        return m->joy;
    case 0x12:
        return m->link_in;
    case 0x13:
        // The sender reads this address eight times after loading the byte.
        if (m->link_clocks && !--m->link_clocks)
            m->link_ready = 1;
        return 0;
    case 0x14:
        if ((addr & 7) == 6)
            return m->vram[vram_port(m)];
        break;
    }
    if (addr == 0x5800) {
        m->available = 1;
        return 0;
    }
    if (addr == 0x5a00)
        return m->available ? 3 : 1;
    return 0;
}

static void write_bus(machine_t *m, uint16_t addr, uint8_t data)
{
    if (addr < 0x2000)
        m->ram[addr & 1023] = data;
    else if (addr >= 0x6000 && addr < 0xe000)
        cartridge_write(m, addr, data);
    else if (m->cable && (addr >> 10) == 0x11) {
        m->link_out = data;
        m->link_clocks = 8;
    } else if ((addr >> 10) == 0x10) {
#ifdef GAMATE_TRACE_PSG
        GAMATE_TRACE_PSG(addr & 15, data);
#endif
        psg_write(&m->psg, addr & 15, data);
    } else if ((addr >> 10) == 0x14)
        switch (addr & 7) {
        case 1:
            m->lcd = data;
            break;
        case 2:
            m->scroll_x = data;
            break;
        case 3:
            m->scroll_y = data;
            break;
        case 4:
            m->plane = data >> 7;
            m->cursor = (m->cursor & 0x1fe0) | (data & 31);
            break;
        case 5:
            m->cursor = (m->cursor & 31) | (data << 5);
            break;
        case 7:
            m->vram[vram_port(m)] = data;
            break;
        }
}

#define SPREAD_BIT(byte, pixel) (((uint64_t)(((byte) >> (7 - (pixel))) & 1)) << (8 * (pixel)))
#define SPREAD(byte)                                                                               \
    (SPREAD_BIT(byte, 0) | SPREAD_BIT(byte, 1) | SPREAD_BIT(byte, 2) | SPREAD_BIT(byte, 3) |          \
     SPREAD_BIT(byte, 4) | SPREAD_BIT(byte, 5) | SPREAD_BIT(byte, 6) | SPREAD_BIT(byte, 7))
#define SPREAD4(b) SPREAD(b), SPREAD((b) + 1), SPREAD((b) + 2), SPREAD((b) + 3)
#define SPREAD16(b) SPREAD4(b), SPREAD4((b) + 4), SPREAD4((b) + 8), SPREAD4((b) + 12)
#define SPREAD64(b) SPREAD16(b), SPREAD16((b) + 16), SPREAD16((b) + 32), SPREAD16((b) + 48)
static const uint64_t spread[256] = {SPREAD64(0), SPREAD64(64), SPREAD64(128), SPREAD64(192)};
#undef SPREAD64
#undef SPREAD16
#undef SPREAD4
#undef SPREAD
#undef SPREAD_BIT

static inline void store_pixels8(uint8_t *dst, uint64_t pixels)
{
    // The first LCD pixel is in the low byte, regardless of host byte order.
    dst[0] = (uint8_t)pixels;
    dst[1] = (uint8_t)(pixels >> 8);
    dst[2] = (uint8_t)(pixels >> 16);
    dst[3] = (uint8_t)(pixels >> 24);
    dst[4] = (uint8_t)(pixels >> 32);
    dst[5] = (uint8_t)(pixels >> 40);
    dst[6] = (uint8_t)(pixels >> 48);
    dst[7] = (uint8_t)(pixels >> 56);
}

static void store_partial_pixels(uint8_t *dst, uint64_t pixels, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) {
        dst[i] = (uint8_t)pixels;
        pixels >>= 8;
    }
}

static void scanline(const machine_t *m, unsigned line, uint8_t *dst)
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
    unsigned swapped = (m->lcd >> 4) & 1u;
    const uint8_t *low = m->vram + y * 64 + swapped;
    const uint8_t *high = m->vram + y * 64 + (swapped ^ 1u);
    unsigned tile = x >> 3, skip = x & 7u;
    unsigned remaining = WIDTH;
    if (skip) {
        uint64_t pixels = spread[low[tile * 2]] | (spread[high[tile * 2]] << 1);
        unsigned lead = 8 - skip;
        store_partial_pixels(dst, pixels >> (8 * skip), lead);
        dst += lead;
        remaining -= lead;
        tile = (tile + 1) & 31u;
    }
    for (; remaining >= 8; remaining -= 8) {
        store_pixels8(dst, spread[low[tile * 2]] | (spread[high[tile * 2]] << 1));
        dst += 8;
        tile = (tile + 1) & 31u;
    }
    if (remaining)
        store_partial_pixels(dst, spread[low[tile * 2]] | (spread[high[tile * 2]] << 1), remaining);
}

static unsigned line_cycles(machine_t *m)
{
    // Distribute fractional clocks across scanlines at MAME's 60.8093 Hz.
    uint64_t budget = m->line_phase + (uint64_t)CPU_HZ * 10000;
    const unsigned divisor = 608093u * HEIGHT;
    m->line_phase = (uint32_t)(budget % divisor);
    return (unsigned)(budget / divisor);
}

static GAM8_NOINLINE void machine_event_begin(machine_t *m)
{
    // All preceding ticks in this span were event-free. The timer for the
    // current tick must reach the CPU before its bus access.
    advance_idle_clocks(m, m->event_span - 1u);
    if (!--m->irq_timer) {
        m->irq_timer = 16384;
        m->irq_width = 10;
    }
    m->irq_line = m->irq_width != 0;
}

static GAM8_NOINLINE void machine_event(machine_t *m, int16_t *pcm, size_t *samples)
{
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
    machine_rebuild_timing(m);
}

typedef struct {
    int16_t *pcm;
    size_t samples;
} run_t;

static void cpu_run(machine_t *m, unsigned budget, run_t *out)
{
    while (budget) {
        unsigned idle = m->countdown - 1u;
        if (!idle) {
            // The event tick is traced before IRQ changes, then executes its
            // single bus access before advancing the sound clocks.
            GAMATE_TRACE_CLOCK();
            m->countdown = 0;
            machine_event_begin(m);
            cpu_cycles(m, 1, m->irq_line);
            machine_event(m, out->pcm, &out->samples);
            --budget;
        } else {
#ifdef GAMATE_TRACE_INSTRUCTION
            // A prefetch probe can snapshot the exact tick before its access.
            unsigned span = 1;
#else
            unsigned span = idle < budget ? idle : budget;
#endif
            m->countdown -= span;
            cpu_cycles(m, span, m->irq_line);
            budget -= span;
        }
    }
}

size_t machine_frame(machine_t *m, uint8_t *pixels, int16_t *pcm)
{
    run_t output = {pcm, 0};
    for (unsigned line = 0; line < HEIGHT; ++line) {
        if (pixels)
            scanline(m, line, pixels + line * WIDTH);
        cpu_run(m, line_cycles(m), &output);
    }
    machine_sync(m);
    return output.samples;
}

static void deliver_byte(machine_t *sender, machine_t *receiver)
{
    if (!sender->link_ready)
        return;
    sender->link_ready = 0;
    receiver->link_in = sender->link_out;
    receiver->cpu.nmi_pending = 1;
}

size_t machine_linked_frame(machine_t machines[2], uint8_t *pixels[2], int16_t *pcm[2])
{
    run_t output[2] = {{pcm[0], 0}, {pcm[1], 0}};
    machines[0].cable = machines[1].cable = 1;
    for (unsigned line = 0; line < HEIGHT; ++line) {
        if (pixels) {
            scanline(&machines[0], line, pixels[0] + line * WIDTH);
            scanline(&machines[1], line, pixels[1] + line * WIDTH);
        }
        unsigned cycles = line_cycles(&machines[0]);
        machines[1].line_phase = machines[0].line_phase;
        while (cycles--) {
            cpu_run(&machines[0], 1, &output[0]);
            cpu_run(&machines[1], 1, &output[1]);
            deliver_byte(&machines[0], &machines[1]);
            deliver_byte(&machines[1], &machines[0]);
        }
    }
    machines[0].cable = machines[1].cable = 0;
    machine_sync(&machines[0]);
    machine_sync(&machines[1]);
    return output[0].samples;
}
