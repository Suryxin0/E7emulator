import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import java.util.ArrayList;
import java.util.Collections;

/** Define known GatewayCrypto entry points in an isolated Ghidra project and dump their code. */
public class DefineAndDumpGatewayFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] addresses = getScriptArgs();
        if (addresses.length == 0) {
            addresses = new String[] {
                "140192d90", "140193200", "140194230", "1401925d0",
                "140193a60", "140194350"
            };
        }

        FunctionManager functions = currentProgram.getFunctionManager();
        int transaction = currentProgram.startTransaction("Define GatewayCrypto functions");
        try {
            for (String addressText : addresses) {
                Address address = currentProgram.getAddressFactory()
                    .getDefaultAddressSpace().getAddress(addressText);
                Function function = functions.getFunctionAt(address);
                if (currentProgram.getListing().getInstructionAt(address) == null) {
                    DisassembleCommand command = new DisassembleCommand(address, null, true);
                    boolean decoded = command.applyTo(currentProgram, monitor);
                    println("DISASSEMBLE " + address + " success=" + decoded);
                }
                if (function == null) {
                    Function containing = functions.getFunctionContaining(address);
                    if (containing != null) {
                        println("SKIP " + address + " is inside " + containing.getEntryPoint());
                        continue;
                    }
                    function = createFunction(address, null);
                }
                if (function == null) {
                    println("MISSING " + address);
                } else {
                    println("FUNCTION " + function.getEntryPoint() + " " + function.getName());
                }
            }
        } finally {
            currentProgram.endTransaction(transaction, true);
        }

        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        ReferenceManager references = currentProgram.getReferenceManager();
        for (String addressText : addresses) {
            Address address = currentProgram.getAddressFactory()
                .getDefaultAddressSpace().getAddress(addressText);
            dumpCallSites(address, references, functions);
            Function function = functions.getFunctionAt(address);
            if (function == null) {
                continue;
            }
            dumpFunctionCalls(function);
            DecompileResults result = decompiler.decompileFunction(function, 60, monitor);
            if (result != null && result.decompileCompleted()
                    && result.getDecompiledFunction() != null) {
                println("DECOMPILED " + address + "\n"
                    + result.getDecompiledFunction().getC());
            } else {
                println("DECOMPILE_FAILED " + address);
            }
        }
        decompiler.dispose();
    }

    private void dumpFunctionCalls(Function function) {
        for (Instruction instruction : currentProgram.getListing()
                .getInstructions(function.getBody(), true)) {
            if (!instruction.getFlowType().isCall()) {
                continue;
            }
            StringBuilder destinations = new StringBuilder();
            for (Address destination : instruction.getFlows()) {
                if (destinations.length() > 0) {
                    destinations.append(",");
                }
                destinations.append(destination);
            }
            println("CALL " + function.getEntryPoint() + " at="
                + instruction.getAddress() + " to=" + destinations);
        }
    }

    private void dumpCallSites(Address target, ReferenceManager references,
            FunctionManager functions) {
        for (Reference reference : references.getReferencesTo(target)) {
            Instruction call = currentProgram.getListing()
                .getInstructionAt(reference.getFromAddress());
            Function caller = functions.getFunctionContaining(reference.getFromAddress());
            println("XREF " + target + " from=" + reference.getFromAddress()
                + " caller=" + (caller == null ? "unknown" : caller.getEntryPoint()));
            if (call == null) {
                continue;
            }
            ArrayList<Instruction> preceding = new ArrayList<>();
            Instruction instruction = call.getPrevious();
            for (int count = 0; instruction != null && count < 16; count++) {
                preceding.add(instruction);
                instruction = instruction.getPrevious();
            }
            Collections.reverse(preceding);
            for (Instruction item : preceding) {
                println("  " + item);
            }
            println("  " + call);
            instruction = call.getNext();
            for (int count = 0; instruction != null && count < 4; count++) {
                println("  " + instruction);
                instruction = instruction.getNext();
            }
        }
    }
}
