// The parts of the game in memory: code, constants, variables with a value, addresses of imports, the other variables.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
public class DraftSetup extends GhidraScript {
  public void run() throws Exception {
    Memory m = currentProgram.getMemory();
    MemoryBlock b = m.getBlock(toAddr(0));
    m.split(b, toAddr(0x2062000L));
    MemoryBlock d = m.getBlock(toAddr(0x2062000L));
    m.split(d, toAddr(0x210c000L));
    MemoryBlock got = m.getBlock(toAddr(0x210c000L));
    b.setWrite(false); b.setExecute(true); got.setWrite(false); d.setWrite(true);
    m.createUninitializedBlock("bss", toAddr(0x2129938L), 44123848L, false).setWrite(true);
  }
}
