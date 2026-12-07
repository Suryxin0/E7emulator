import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import java.util.HashSet;
import java.util.Set;

/** Print focused caller addresses and bounded decompilations for startup APIs. */
public class FocusedCallers extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] patterns = getScriptArgs().length == 0
            ? new String[] {"Base_InitializeEx", "Base_RestartAppIfNecessaryAsyncEx2", "Base_GetUser", "Base_SetGameProfile", "Stove_APIModule_Initialize", "Stove_APIModule_GameCheckerForSteam", "Stove_APIModule_GetVersion"}
            : getScriptArgs();
        ReferenceManager refs = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        Set<String> seen = new HashSet<>();
        SymbolIterator iterator = currentProgram.getSymbolTable().getAllSymbols(true);
        while (iterator.hasNext()) {
            Symbol symbol = iterator.next();
            boolean match = false;
            for (String pattern : patterns) if (symbol.getName().contains(pattern)) match = true;
            if (!match || symbol.isExternal()) continue;
            Function target = fm.getFunctionAt(symbol.getAddress());
            if (target == null) continue;
            println("TARGET " + symbol.getName() + " @ " + target.getEntryPoint());
            for (Reference ref : refs.getReferencesTo(target.getEntryPoint())) {
                Function caller = fm.getFunctionContaining(ref.getFromAddress());
                if (caller == null || caller == target) continue;
                String key = symbol.getName() + "|" + caller.getEntryPoint();
                if (!seen.add(key)) continue;
                println("CALLER " + caller.getEntryPoint() + " " + caller.getName() + " via " + ref.getFromAddress());
                DecompileResults result = decomp.decompileFunction(caller, 20, monitor);
                if (result != null && result.decompileCompleted() && result.getDecompiledFunction() != null)
                    println(result.getDecompiledFunction().getC());
            }
        }
        decomp.dispose();
    }
}
