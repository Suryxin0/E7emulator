// Verify the two userdef.xmb references in the archived 1.0.1031.0 x64 build.
// @category E7Emulator
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.charset.StandardCharsets;
import java.util.Set;

public class UserDefaultReferences extends GhidraScript {
    private static final Set<String> LABELS = Set.of("userdef.xmb", "userDefaultRoot",
            "cc.UserDefault", "cc.UserDefault:getInstance", "user.language", "device.max_fps",
            "window.is_full_screen", "window.left", "window.top", "window.width", "window.height");

    private String labelAt(Address address) {
        byte[] data = new byte[32];
        try {
            int bytes = currentProgram.getMemory().getBytes(address, data);
            int end = 0;
            while (end < bytes && data[end] != 0) end++;
            return new String(data, 0, end, StandardCharsets.US_ASCII);
        } catch (Exception ignored) {
            return "";
        }
    }

    @Override
    public void run() throws Exception {
        if (!"09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275"
                .equalsIgnoreCase(currentProgram.getExecutableSHA256())) {
            throw new IllegalArgumentException("Expected the archived build 1.0.1031.0 executable");
        }
        // Begin and exclusive end RVAs from this build's x64 exception directory.
        long[][] ranges = {{0x3888d0, 0x388b40}, {0x388f60, 0x389099}, {0xc6f020, 0xc6f0c7},
                {0x11eed0, 0x11ef74}, {0x141750, 0x141a8b}, {0x14f4f0, 0x14f682}};
        Address base = currentProgram.getImageBase();
        DecompInterface decompiler = new DecompInterface();
        try {
            if (!decompiler.openProgram(currentProgram)) throw new IllegalStateException("Decompiler unavailable");
            for (long[] range : ranges) {
                Address entry = base.add(range[0]);
                AddressSet body = new AddressSet(entry, base.add(range[1] - 1));
                new DisassembleCommand(entry, body, true).applyTo(currentProgram, monitor);
                Function function = getFunctionAt(entry);
                if (function == null) function = createFunction(entry, null);
                if (function == null) throw new IllegalStateException("Function not recovered at " + entry);
                for (Instruction instruction : currentProgram.getListing().getInstructions(body, true)) {
                    // With auto-analysis off, Ghidra may not create the RIP-relative data reference.
                    byte[] op = instruction.getBytes();
                    if (instruction.getMnemonicString().equalsIgnoreCase("LEA") && op.length == 7
                            && (op[1] & 255) == 0x8d && (op[2] & 0xc7) == 5) {
                        int disp = ByteBuffer.wrap(op, 3, 4).order(ByteOrder.LITTLE_ENDIAN).getInt();
                        Address target = instruction.getAddress().add(7L + disp);
                        String label = labelAt(target);
                        if (LABELS.contains(label)) {
                            if (getDataAt(target) == null) createAsciiString(target);
                            println("E7REF function=" + entry + " instruction=" + instruction.getAddress() + " text=" + label);
                        }
                    }
                    for (Address target : instruction.getFlows()) {
                        if (instruction.getFlowType().isCall() && target.equals(base.add(0x3888d0))) {
                            println("E7REF source=" + entry + " calls=userDefaultAccessor");
                        }
                    }
                }
                DecompileResults result = decompiler.decompileFunction(function, 30, monitor);
                if (!result.decompileCompleted()) throw new IllegalStateException(result.getErrorMessage());
                println("E7REF decompiled=" + entry);
                String[] args = getScriptArgs();
                if (args.length == 1) {
                    java.nio.file.Files.writeString(java.nio.file.Path.of(args[0], entry + ".c"),
                            result.getDecompiledFunction().getC());
                }
            }
        } finally {
            decompiler.dispose();
        }
    }
}
