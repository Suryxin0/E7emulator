import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import java.util.HashSet;
import java.util.Set;

public class CallersByAddress extends GhidraScript {
    public void run() throws Exception {
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        Set<String> seen = new HashSet<>();
        for (String arg : getScriptArgs()) {
            Address targetAddress = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(arg);
            Function target = currentProgram.getFunctionManager().getFunctionContaining(targetAddress);
            if (target == null) { println("MISSING " + arg); continue; }
            println("TARGET " + target.getEntryPoint() + " " + target.getName());
            for (Reference ref : currentProgram.getReferenceManager().getReferencesTo(target.getEntryPoint())) {
                Function caller = currentProgram.getFunctionManager().getFunctionContaining(ref.getFromAddress());
                if (caller == null || caller == target || !seen.add(arg + "|" + caller.getEntryPoint())) continue;
                println("CALLER " + caller.getEntryPoint() + " " + caller.getName() + " via " + ref.getFromAddress());
                DecompileResults result = decomp.decompileFunction(caller, 45, monitor);
                if (result != null && result.decompileCompleted() && result.getDecompiledFunction() != null)
                    println(result.getDecompiledFunction().getC());
            }
        }
        decomp.dispose();
    }
}
