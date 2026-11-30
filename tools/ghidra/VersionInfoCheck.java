import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.nio.*;
import java.nio.charset.StandardCharsets;

public class VersionInfoCheck extends GhidraScript {
    public void run() throws Exception {
        if (!"09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275".equalsIgnoreCase(currentProgram.getExecutableSHA256())) throw new IllegalStateException("Unexpected executable");
        Address base = currentProgram.getImageBase();
        for (long[] bounds : new long[][]{{0x141d20,0x142765},{0x137cd0,0x138a5c},{0x1495f0,0x14a5df}}) {
            Address start = base.add(bounds[0]);
            AddressSet body = new AddressSet(start,base.add(bounds[1]-1));
            new DisassembleCommand(start,body,true).applyTo(currentProgram,monitor);
            for (Instruction i : currentProgram.getListing().getInstructions(body,true)) {
                if (i.getAddress().subtract(base)>=0x141e32 && i.getAddress().subtract(base)<=0x141e75) println("KEY "+i.getAddress()+" "+i); byte[] op = i.getBytes();
                if (!i.getMnemonicString().equalsIgnoreCase("LEA") || op.length!=7 || (op[2]&0xc7)!=5) continue;
                Address target=i.getAddress().add(7L+ByteBuffer.wrap(op,3,4).order(ByteOrder.LITTLE_ENDIAN).getInt());
                if (target.equals(base.add(0x137cd0))) println("RESULT_HANDLER "+i.getAddress()+" "+target); byte[] b=new byte[128];
                if(!currentProgram.getMemory().contains(target)) continue;
                int n=currentProgram.getMemory().getBytes(target,b),end=0;
                while(end<n && b[end]>=32 && b[end]<=126) end++;
                String label=new String(b,0,end,StandardCharsets.US_ASCII);
                if(label.contains("verinfo")||label.contains("version info")||label.contains("version data")||label.contains("remote_environment")||label.contains("region=world_kor")||label.startsWith("ssra.")||label.contains("stove.environment"))
                    println("VERSION "+start+" "+i.getAddress()+" "+label);
            }
        }
    }
}
