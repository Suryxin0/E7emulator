import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.math.BigInteger;

public class DumpFunctions extends GhidraScript {
    public void run() throws Exception {
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        String[] args = getScriptArgs();
        for (String arg : args) {
            Address address = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(arg);
            Function function = currentProgram.getFunctionManager().getFunctionContaining(address);
            if (function == null) { println("MISSING " + arg); continue; }
            println("FUNCTION " + function.getEntryPoint() + " " + function.getName());
            DecompileResults result = decomp.decompileFunction(function, 60, monitor);
            if (result != null && result.decompileCompleted() && result.getDecompiledFunction() != null)
                println(result.getDecompiledFunction().getC());
        }
        decomp.dispose();
    }
}
