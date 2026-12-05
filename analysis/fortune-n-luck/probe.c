#include "machine.h"
#include <stdio.h>
#include <string.h>

static machine_t consoles[2];
static cart_t cartridge;
static uint8_t screens[2][WIDTH * HEIGHT];
static int16_t audio[2][2048];
static unsigned frame;
static FILE *trace;
static unsigned lo, hi;
static uint8_t executed[9][65536];
static unsigned forced_bank, forced_pc, forced_value;

static void instruction(machine_t *m)
{
    unsigned pc = m->cpu.PC;
    unsigned bank = pc >= 0xe000 ? 8 : pc >= 0xa000 ? m->bank & 7 : 0;
    if (m->unlocked && pc >= 0x6000)
        executed[bank][pc] = 1;
    if (trace && pc >= lo && pc <= hi)
        fprintf(trace, "%u %td %u %04x %02x %02x %02x %02x\n",
                frame, m - consoles, bank, pc, m->cpu.A, m->cpu.X, m->cpu.Y, m->cpu.P);
    if (pc == forced_pc && bank == forced_bank)
        m->cpu.A = forced_value;
}

#define GAMATE_TRACE_INSTRUCTION(m) instruction(m)
#include "machine.c"

__declspec(dllexport) void boot(const uint8_t *rom_data, const uint8_t *bios_data)
{
    machine_cart(&cartridge, rom_data, 131072, bios_data, BANKED);
    machine_power(&consoles[0], &cartridge);
    machine_power(&consoles[1], &cartridge);
    frame = 0;
}

__declspec(dllexport) void run(unsigned frames, unsigned pad0, unsigned pad1, int linked)
{
    uint8_t *pixels[] = {screens[0], screens[1]};
    int16_t *pcm[] = {audio[0], audio[1]};
    consoles[0].joy = ~pad0;
    consoles[1].joy = ~pad1;
    while (frames--) {
        ++frame;
        if (linked)
            machine_linked_frame(consoles, pixels, pcm);
        else
            machine_frame(&consoles[0], pixels[0], pcm[0]);
    }
}

__declspec(dllexport) uint8_t *screen(unsigned side) { return screens[side]; }
__declspec(dllexport) uint8_t *ram(unsigned side) { return consoles[side].ram; }
__declspec(dllexport) unsigned counter(void) { return frame; }
// Keep the raw snapshot layout from before cart and cable were added.
enum {
    SNAPSHOT_END = offsetof(machine_t, link_ready) + sizeof(uint8_t),
    SNAPSHOT_ALIGN = _Alignof(uint32_t),
    SNAPSHOT_MACHINE = (SNAPSHOT_END + SNAPSHOT_ALIGN - 1) / SNAPSHOT_ALIGN * SNAPSHOT_ALIGN
};
_Static_assert(SNAPSHOT_MACHINE <= offsetof(machine_t, cart), "snapshot includes runtime context");
__declspec(dllexport) unsigned state_size(void) { return 2 * SNAPSHOT_MACHINE + sizeof(frame); }
__declspec(dllexport) void snapshot(uint8_t *data, int load)
{
    for (unsigned i = 0; i < 2; ++i) {
        if (load) {
            memcpy(&consoles[i], data, SNAPSHOT_MACHINE);
            machine_rebuild_timing(&consoles[i]);
        } else {
            memcpy(data, &consoles[i], SNAPSHOT_MACHINE);
        }
        data += SNAPSHOT_MACHINE;
    }
    if (load)
        memcpy(&frame, data, sizeof(frame));
    else
        memcpy(data, &frame, sizeof(frame));
}

__declspec(dllexport) void force_a(unsigned bank, unsigned pc, unsigned value)
{
    forced_bank = bank;
    forced_pc = pc;
    forced_value = value;
}

__declspec(dllexport) void start_trace(const char *path, unsigned first, unsigned last)
{
    if (trace)
        fclose(trace);
    trace = path ? fopen(path, "w") : NULL;
    lo = first;
    hi = last;
}

__declspec(dllexport) void coverage(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (f) {
        fwrite(executed, sizeof(executed), 1, f);
        fclose(f);
    }
}
