// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
typedef struct {
    uint16_t PC, SP, TMP, micro;
    uint8_t A, X, Y, P, TMP2, IR, irq_sampled, irq_taken, nmi_pending;
} cpu_t;

enum { WIDTH = 160, HEIGHT = 150, CPU_HZ = 2216500, SAMPLE_RATE = 48000 };
enum board { PLAIN, BANKED, MULTI };
typedef struct {
    const uint8_t *rom, *bios;
    size_t mask;
    enum board type;
} cart_t;

typedef struct {
    uint8_t reg[16], tone[3], noise_phase, attack, hold, alternate, holding, step;
    uint16_t count[3], noise_count;
    uint32_t rng, env_count;
    int16_t output[2];
} psg_t;
typedef struct {
    cpu_t cpu;
    uint8_t ram[1024], vram[16384];
    uint8_t lcd, scroll_x, scroll_y, plane, bank, multibank;
    uint8_t available, prot_bit, prot_byte, prot_seq, failed, replying, unlocked;
    uint16_t cursor, irq_timer;
    uint8_t irq_width, joy, sound_head, filter_base;
    int16_t sound_ring[32][2];
    uint32_t sound_phase, filter_phase;
    uint32_t audio_phase, line_phase;
    psg_t psg;
    uint8_t link_out, link_in, link_clocks, link_ready;
    // Runtime context, excluded from the savestate.
    const cart_t *cart;
    uint8_t cable;
    uint8_t countdown, event_span;
    bool irq_line;
    // Bus cycles left in the current cpu_accesses call.
    unsigned budget;
} machine_t;

// The caller keeps cart and its ROM/BIOS data alive while the machine uses them.
void machine_power(machine_t *m, const cart_t *cart);
void machine_reset(machine_t *m);
// Materialize elapsed ticks at a boundary between complete bus cycles.
void machine_sync(machine_t *m);
// Rebuild the runtime clocks after restoring canonical timer and phase fields.
void machine_rebuild_timing(machine_t *m);
void machine_cart(cart_t *cart, const uint8_t *rom, size_t size, const uint8_t *bios, enum board type);
// Pass NULL for pixels to step a frame without rasterizing the LCD.
size_t machine_frame(machine_t *m, uint8_t *pixels, int16_t *pcm);
size_t machine_linked_frame(machine_t machines[2], uint8_t *pixels[2], int16_t *pcm[2]);
bool machine_cart_size_supported(size_t size);
enum board machine_board(uint32_t crc, size_t size, bool use_multicart);
uint32_t gamate_crc32(const void *data, size_t size);
void psg_write(psg_t *p, unsigned reg, uint8_t data);
void psg_tick(psg_t *p);

bool machine_cpu_valid(const cpu_t *c);
