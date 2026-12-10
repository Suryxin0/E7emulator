import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;

/** Dump bytes around GatewayCrypto label and identifier constants. */
public class DumpGatewayConstants extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] addresses = getScriptArgs();
        if (addresses.length == 0) {
            addresses = new String[] {
                "141a1e530", "141a1e558", "141a1e588", "141a1e5a8",
                "141a1e5c8", "141a1e5e8", "141a1e608", "141a1e618"
            };
        }
        Memory memory = currentProgram.getMemory();
        for (String addressText : addresses) {
            Address address = currentProgram.getAddressFactory()
                .getDefaultAddressSpace().getAddress(addressText);
            StringBuilder hex = new StringBuilder();
            StringBuilder ascii = new StringBuilder();
            boolean terminated = false;
            for (int offset = 0; offset < 64 && !terminated; offset++) {
                byte value = memory.getByte(address.add(offset));
                if (hex.length() > 0) {
                    hex.append(' ');
                }
                hex.append(String.format("%02x", value & 0xff));
                int unsigned = value & 0xff;
                if (unsigned == 0) {
                    ascii.append("\\0");
                    terminated = true;
                } else if (unsigned >= 0x20 && unsigned <= 0x7e) {
                    ascii.append((char) unsigned);
                } else {
                    ascii.append('.');
                }
            }
            println("CONST " + address + "\nHEX " + hex + "\nASCII " + ascii);
        }
    }
}
