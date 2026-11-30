import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;

public class MarkBiosApi extends GhidraScript {
    private static final String[][] API = {
        {"DrawBitLogo", "Draw the 32x8 BIT logo at X=$40, Y=$8C."},
        {"Wait8IrqTicks", "Wait for $0B >= 8, then clear $0B."},
        {"Wait5IrqTicks", "Wait for $0B >= 5, then clear $0B."},
        {"Wait24IrqTicks", "Wait for $0B >= 24, then clear $0B."},
        {"ClearMainVram", "Clear both planes, 32 byte-columns by 200 rows."},
        {"ClearTilemapVram", "Clear the auxiliary tilemap area of plane 0."},
        {"DrawText", "$00/$01 -> length-prefixed text. X,Y = pixel position. Uses cartridge font tables."},
        {"BlitBitmap", "$00/$01 and $02/$03 -> planes. X,Y = pixel position. $1C/$1D = width/height."},
        {"DrawTilemapRuns", "$00/$01 -> rows of tile/count pairs. $06/$07 and $08/$09 -> plane tilesets."},
        {"LoadTilemapRuns", "$00/$01 -> rows of tile/count pairs written to auxiliary VRAM."},
        {"DrawTilemap", "$00/$01 -> rows of tile IDs. $06/$07 and $08/$09 -> plane tilesets."},
        {"LoadTilemap", "$00/$01 -> rows of tile IDs written directly to auxiliary VRAM."},
        {"InitSpriteTable", "Mark all 16 eight-byte records beginning at $21 inactive."},
        {"DrawSprites", "Restore tile backgrounds and draw active sprites from the table at $21."},
        {"FillPlane0", "A = pattern. X,Y = pixel position. $1C/$1D = width/height."},
        {"FillPlane1", "A = pattern. X,Y = pixel position. $1C/$1D = width/height."},
        {"NextRandomByte", "Advance the shift register in $12/$13. Return low byte in A, preserve X/Y."},
        {"FormatNibbles", "A/X/Y -> a length-prefixed six-character buffer at $A1."},
        {"ShowCartridgeChecksum", "Clear the main VRAM and display the sum of cartridge bytes $7000-$7FFF."},
    };

    @Override
    public void run() throws Exception {
        for (int i = 0; i < API.length; i++) {
            var entry = toAddr(0xF000 + 3*i);
            int targetOffset = getShort(entry.add(1)) & 0xFFFF;
            var target = toAddr(targetOffset);
            var body = getFunctionAt(target);
            if (getFunctionAt(entry) == null || body == null) {
                throw new IllegalStateException("Missing function for BIOS slot " + entry);
            }
            String name = API[i][0];
            String description = API[i][1];
            body.setName(name + "_impl", SourceType.USER_DEFINED);
            createLabel(entry, "BIOS_" + name, true);
            setPlateComment(entry, description + "\nMirror entry: " +
                String.format("$%04X", 0xE000 + 3*i) + ".");
            setPlateComment(target, description);
        }
    }
}
