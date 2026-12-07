import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;

/** Inspect data and code references to a selected address in the current program. */
public class InspectStringXrefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        for (String arg : getScriptArgs()) {
            Address target = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(arg);
            println("TARGET " + target);
            Data data = currentProgram.getListing().getDataContaining(target);
            if (data != null) println("DATA " + data.getMinAddress() + " " + data.getDataType() + " " + data.getValue());
            ReferenceManager refs = currentProgram.getReferenceManager();
            for (Reference ref : refs.getReferencesTo(target)) {
                Address from = ref.getFromAddress();
                Instruction ins = currentProgram.getListing().getInstructionAt(from);
                Function fn = currentProgram.getFunctionManager().getFunctionContaining(from);
                println("REF " + from + " " + ref.getReferenceType() + " ins=" + (ins == null ? "<none>" : ins.toString()) +
                    " fn=" + (fn == null ? "<none>" : fn.getEntryPoint() + " " + fn.getName()));
            }
        }
    }
}
