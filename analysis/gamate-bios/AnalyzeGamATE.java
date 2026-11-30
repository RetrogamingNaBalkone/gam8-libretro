import ghidra.app.script.GhidraScript;

public class AnalyzeGamATE extends GhidraScript {
    @Override
    public void run() throws Exception {
        var rom = currentProgram.getMemory().getBlock(toAddr(0xF000));
        rom.setName("BIOS_ROM");
        rom.setExecute(true);
        var ram = currentProgram.getMemory().createUninitializedBlock("Work_RAM", toAddr(0x0200), 0x200, false);
        ram.setWrite(true);
        ram.setExecute(true);
        var io = currentProgram.getMemory().createUninitializedBlock("Hardware_IO", toAddr(0x4000), 0x2000, false);
        io.setWrite(true);
        io.setVolatile(true);
        var cart = currentProgram.getMemory().createUninitializedBlock("Cartridge", toAddr(0x6000), 0x8000, false);
        cart.setWrite(true);
        cart.setExecute(true);

        String[] vectors = {"NMI", "Reset", "IRQ_BRK"};
        for (int i = 0; i < vectors.length; i++) {
            var slot = toAddr(0xFFFA + 2*i);
            int target = getShort(slot) & 0xFFFF;
            createLabel(slot, vectors[i] + "_vector", true);
            if (getDataAt(slot) == null || !getDataAt(slot).isDefined()) createWord(slot);
            defineEntry(target, vectors[i]);
        }

        // Every slot is a three-byte absolute JMP callable by cartridge code.
        for (int slot = 0xF000; slot < 0xF039; slot += 3) {
            var address = toAddr(slot);
            if ((getByte(address) & 0xff) != 0x4c) {
                throw new IllegalStateException("Expected JMP at " + address);
            }
            defineEntry(slot, String.format("BIOS_%04X", slot));
        }

        createLabel(toAddr(0x000B), "BIOS_irq_ticks", true);
        createLabel(toAddr(0x000C), "BIOS_cart_interrupts_enabled", true);
        createLabel(toAddr(0x4000), "PSG_registers", true);
        createLabel(toAddr(0x4400), "Controller_port", true);
        createLabel(toAddr(0x4800), "Serial_input", true);
        createLabel(toAddr(0x5001), "LCD_control", true);
        createLabel(toAddr(0x5002), "LCD_scroll_x", true);
        createLabel(toAddr(0x5003), "LCD_scroll_y", true);
        createLabel(toAddr(0x5004), "LCD_column_plane", true);
        createLabel(toAddr(0x5005), "LCD_row", true);
        createLabel(toAddr(0x5006), "LCD_read_data", true);
        createLabel(toAddr(0x5007), "LCD_write_data", true);
        createLabel(toAddr(0x5800), "Cart_ready_read", true);
        createLabel(toAddr(0x5900), "Cart_control", true);
        createLabel(toAddr(0x5A00), "Cart_status", true);
        createLabel(toAddr(0x6020), "Cartridge_start", true);
        createLabel(toAddr(0x6023), "Cartridge_NMI", true);
        createLabel(toAddr(0x6026), "Cartridge_IRQ", true);
        createLabel(toAddr(0x0200), "Reset_trampoline_RAM", true);
    }

    private void defineEntry(int offset, String name) throws Exception {
        var address = toAddr(offset);
        disassemble(address);
        if (getFunctionAt(address) == null) createFunction(address, name);
        else createLabel(address, name, true);
    }
}
