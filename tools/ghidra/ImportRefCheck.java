import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

/** Emit call-site references to selected imported APIs without changing the program. */
public class ImportRefCheck extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] modules = getScriptArgs().length == 0
            ? new String[] {"APIModule.dll", "BaseSDK.dll", "steam_api64.dll"}
            : getScriptArgs();
        SymbolTable symbols = currentProgram.getSymbolTable();
        ReferenceManager refs = currentProgram.getReferenceManager();
        FunctionManager functions = currentProgram.getFunctionManager();
        Listing listing = currentProgram.getListing();
        for (Symbol symbol : symbols.getAllSymbols(true)) {
            if (!symbol.isExternal()) continue;
            String namespace = symbol.getParentNamespace() == null ? "" : symbol.getParentNamespace().getName();
            boolean selected = false;
            for (String module : modules) if (namespace.equalsIgnoreCase(module)) selected = true;
            if (!selected) continue;
            println("IMPORT " + namespace + "!" + symbol.getName() + " @ " + symbol.getAddress());
            for (Reference ref : refs.getReferencesTo(symbol.getAddress())) {
                Instruction instruction = listing.getInstructionAt(ref.getFromAddress());
                Function function = functions.getFunctionContaining(ref.getFromAddress());
                println("  REF " + ref.getFromAddress() + " " + ref.getReferenceType() +
                    " ins=" + (instruction == null ? "<none>" : instruction.toString()) +
                    " fn=" + (function == null ? "<none>" : function.getEntryPoint() + " " + function.getName()));
            }
        }
    }
}
