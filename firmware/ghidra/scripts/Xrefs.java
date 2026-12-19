// args: outfile addr... ; prints references to each address (and functions containing them)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
public class Xrefs extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs(); PrintWriter pw = new PrintWriter(new FileWriter(a[0], true));
    for (int i=1;i<a.length;i++){ Address ad=toAddr(a[i]); pw.println("== refs to "+ad);
      for (Reference r: getReferencesTo(ad)) { Function f=getFunctionContaining(r.getFromAddress());
        pw.println("  "+r.getFromAddress()+" "+r.getReferenceType()+" in "+(f==null?"?":f.getName()+"@"+f.getEntryPoint())); } }
    pw.close();
  }
}
