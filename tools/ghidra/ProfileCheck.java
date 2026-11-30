import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;

public class ProfileCheck extends GhidraScript {
    public void run() throws Exception {
        if (!"09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275".equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IllegalStateException();
        Address base = currentProgram.getImageBase();
        Address start = base.add(0x1cd860);
        AddressSet body = new AddressSet(start,base.add(0x1cdfac));
        new DisassembleCommand(start,body,true).applyTo(currentProgram,monitor);
        for (Instruction i : currentProgram.getListing().getInstructions(body,true)) {
            println("PROFILE " + i.getAddress() + " " + i);
        }
    }
}
