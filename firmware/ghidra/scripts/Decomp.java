// args: outfile addr1 addr2 ... ; decompiles containing functions (creates function if needed)
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class Decomp extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    PrintWriter pw = new PrintWriter(new FileWriter(a[0], true));
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    for (int i=1;i<a.length;i++) {
      Address ad = toAddr(a[i]);
      Function f = getFunctionContaining(ad);
      if (f == null) { disassemble(ad); f = createFunction(ad, null); }
      if (f == null) { pw.println("// no function at "+a[i]); continue; }
      DecompileResults r = di.decompileFunction(f, 120, monitor);
      pw.println("// ===== "+f.getName()+" @ "+f.getEntryPoint()+" (query "+a[i]+")");
      pw.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// FAILED "+r.getErrorMessage());
    }
    pw.close();
  }
}
