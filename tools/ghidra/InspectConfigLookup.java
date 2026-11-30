import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;

public class InspectConfigLookup extends GhidraScript {
    public void run() throws Exception {
        if (!"09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275".equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IllegalStateException("Unexpected executable");
        Address base=currentProgram.getImageBase();
        for(String arg:getScriptArgs()) {
            String[] parts=arg.split("-");
            Address lo=base.add(Long.parseLong(parts[0],16));
            Address hi=base.add(Long.parseLong(parts[1],16)-1);
            AddressSet region=new AddressSet(lo,hi);
            new DisassembleCommand(lo,region,true).applyTo(currentProgram,monitor);
            for (Instruction ins:currentProgram.getListing().getInstructions(region,true))
                println("LOOK "+ins.getAddress()+" "+ins.toString());
        }
    }
}
