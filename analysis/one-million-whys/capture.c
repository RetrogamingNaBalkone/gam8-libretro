#include "machine.h"

static machine_t console, campaign_checkpoint, bonus_checkpoint;
static cart_t cartridge;
static uint8_t screen[WIDTH * HEIGHT], captured_screen[WIDTH * HEIGHT];
static int16_t audio[2048];
static unsigned mode, captured, campaign_ready, bonus_ready;
enum { PLAY, ROOM, ENTER_BONUS, BONUS_ROOM };

static void capture(machine_t *m);
static void select_bonus_board(void);
static void save_checkpoint(machine_t *checkpoint, const machine_t *m);

static void instruction(machine_t *m)
{
    unsigned pc = m->cpu.PC;
    if (mode == PLAY && pc == 0x64aa) {
        save_checkpoint(&campaign_checkpoint, m);
        campaign_ready = 1;
    }
    if (mode == ROOM && pc == 0x6507) {
        // Clear the LCD, draw the base layers, and hold before the room script.
        static const uint8_t draw_room[] = {
            0x20, 0x65, 0x8f, 0x20, 0x80, 0x8f, 0x4c, 0x06, 0x03
        };
        for (unsigned i = 0; i < sizeof(draw_room); ++i)
            m->ram[0x300 + i] = draw_room[i];
        m->cpu.PC = 0x0300;
    }
    if (mode == ROOM && pc == 0x0306 && !captured)
        capture(m);
    if (mode == ENTER_BONUS && pc == 0x6414)
        m->ram[0x25a] = 3;
    if (mode == ENTER_BONUS && pc == 0x6438)
        select_bonus_board();
    if (mode == ENTER_BONUS && m->multibank == 30 && pc == 0xb2d7) {
        save_checkpoint(&bonus_checkpoint, m);
        bonus_ready = 1;
    }
    if (mode == BONUS_ROOM && m->multibank == 30 && pc == 0x9adc && !captured)
        capture(m);
}

#define GAMATE_TRACE_INSTRUCTION(m) instruction(m)
#include "machine.c"

static void save_checkpoint(machine_t *checkpoint, const machine_t *m)
{
    *checkpoint = *m;
    // This hook runs before the bus access. Match the old snapshot timing:
    // completed ticks plus the IRQ timer decrement for the current tick.
    if (checkpoint->countdown) {
        ++checkpoint->countdown;
        machine_sync(checkpoint);
        --checkpoint->irq_timer;
    }
    machine_rebuild_timing(checkpoint);
}

static void select_bonus_board(void)
{
    cartridge.type = MULTI;
}

static void capture(machine_t *m)
{
    for (unsigned line = 0; line < HEIGHT; ++line)
        scanline(m, line, captured_screen + line * WIDTH);
    captured = 1;
}

__declspec(dllexport) void boot(const uint8_t *cart_data, const uint8_t *bios_data)
{
    machine_cart(&cartridge, cart_data, 524288, bios_data, BANKED);
    machine_power(&console, &cartridge);
    mode = PLAY;
    campaign_ready = bonus_ready = 0;
}

__declspec(dllexport) void run(unsigned frames, unsigned pad)
{
    console.joy = (uint8_t)~pad;
    while (frames--)
        machine_frame(&console, screen, audio);
}

__declspec(dllexport) const uint8_t *lcd(void) { return screen; }
__declspec(dllexport) unsigned scene(void) { return console.ram[0x259]; }
__declspec(dllexport) void enter_bonus(void) { mode = ENTER_BONUS; }

__declspec(dllexport) const uint8_t *room_screen(unsigned room)
{
    if (!campaign_ready)
        return NULL;
    console = campaign_checkpoint;
    console.ram[0x259] = room;
    mode = ROOM;
    captured = 0;
    for (unsigned i = 0; i < 250 && !captured; ++i)
        run(1, 0);
    return captured ? captured_screen : NULL;
}

__declspec(dllexport) const uint8_t *bonus_screen(unsigned room, unsigned preceding_stages)
{
    if (!bonus_ready)
        return NULL;
    console = bonus_checkpoint;
    console.ram[0xff] = room;
    console.ram[0x3f0] = preceding_stages;
    console.ram[0x24c] = 0;
    mode = BONUS_ROOM;
    captured = 0;
    for (unsigned i = 0; i < 250 && !captured; ++i)
        run(1, 0);
    return captured ? captured_screen : NULL;
}
