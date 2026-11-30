import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.HexFormat;

public class DumpListings extends GhidraScript {
    @Override
    public void run() throws Exception {
        var output = Path.of(getScriptArgs()[0]);
        var name = currentProgram.getName();
        var decompiler = new DecompInterface();
        try (var pseudocode = Files.newBufferedWriter(output.resolve(name + ".c.txt"));
             var assembly = Files.newBufferedWriter(output.resolve(name + ".asm.txt"))) {
            if (!decompiler.openProgram(currentProgram)) {
                throw new IllegalStateException(decompiler.getLastMessage());
            }
            boolean first = true;
            for (Function function : currentProgram.getListing().getFunctions(true)) {
                if (function.getEntryPoint().getOffset() < 0xF000) continue;
                if (!first) pseudocode.write("\n");
                first = false;
                var result = decompiler.decompileFunction(function, 20, monitor);
                pseudocode.write(String.format("%s %s %s\n", function.getEntryPoint(),
                    function.getName(), function.getBody()));
                if (!result.decompileCompleted()) {
                    throw new IllegalStateException(function.getName() + ": " + result.getErrorMessage());
                }
                pseudocode.write(result.getDecompiledFunction().getC()
                    .replace("\r\n", "\n").replaceAll("(?m)[ \\t]+$", "").stripTrailing());
                pseudocode.write("\n");
            }
            for (Instruction instruction : currentProgram.getListing().getInstructions(true)) {
                assembly.write(String.format("%s %-9s %s\n", instruction.getAddress(),
                    HexFormat.of().formatHex(instruction.getBytes()), instruction));
            }
        } finally {
            decompiler.dispose();
        }
    }
}
