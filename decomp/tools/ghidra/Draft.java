// Decompiles the functions of a job that tools/draft.py wrote. All names in it are plain words; draft.py knows what they stand for.
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Draft extends GhidraScript {
  Map<String, DataType> types = new HashMap<>();

  DataType type(String t) {
    if (t.endsWith("*")) {
      DataType to = type(t.substring(0, t.length() - 1));
      return new PointerDataType(to == null ? VoidDataType.dataType : to, 8);
    }
    if (t.endsWith("]")) {
      int i = t.lastIndexOf('[');
      int n = Integer.parseInt(t.substring(i + 1, t.length() - 1));
      DataType e = type(t.substring(0, i));
      return e == null || e.getLength() <= 0 || n == 0 ? null : new ArrayDataType(e, n, e.getLength());
    }
    return types.get(t);
  }

  public void run() throws Exception {
    String dir = getScriptArgs()[0], job = getScriptArgs()[1];
    Object[] scalars = {"bool", BooleanDataType.dataType, "char", CharDataType.dataType, "schar", SignedCharDataType.dataType,
      "uchar", UnsignedCharDataType.dataType, "short", ShortDataType.dataType, "ushort", UnsignedShortDataType.dataType,
      "int", IntegerDataType.dataType, "uint", UnsignedIntegerDataType.dataType, "long", LongLongDataType.dataType,
      "ulong", UnsignedLongLongDataType.dataType, "float", FloatDataType.dataType, "double", DoubleDataType.dataType,
      "void", VoidDataType.dataType};
    for (int i = 0; i < scalars.length; i += 2) types.put((String) scalars[i], (DataType) scalars[i + 1]);
    // types.tsv: S name size (a class), F offset type name (its fields), V name slot;slot;... (a table)
    List<String[]> lines = new ArrayList<>();
    for (String l : Files.readAllLines(Paths.get(dir, "types.tsv"))) lines.add(l.split("\t", -1));
    for (String[] l : lines) if (l[0].equals("S")) types.put(l[1], new StructureDataType(l[1], Integer.parseInt(l[2])));
    for (String[] l : lines) if (l[0].equals("V")) {
      StructureDataType s = new StructureDataType(l[1], 0);
      if (!l[2].isEmpty()) for (String slot : l[2].split(";")) s.add(new PointerDataType(VoidDataType.dataType, 8), 8, slot, null);
      types.put(l[1], s);
    }
    Structure cur = null;
    for (String[] l : lines) {
      if (l[0].equals("S")) cur = (Structure) types.get(l[1]);
      if (l[0].equals("F")) {
        int off = Integer.parseInt(l[1]);
        DataType t = type(l[2]);
        if (t == null || t.getLength() <= 0 || off + t.getLength() > cur.getLength()) continue;
        try { cur.replaceAtOffset(off, t, t.getLength(), l[3], null); } catch (Exception e) { }
      }
    }
    // the job: F address name result this parameters (declare), L address name (a variable), D address (decompile)
    FunctionManager fm = currentProgram.getFunctionManager();
    List<Address> wanted = new ArrayList<>();
    for (String l : Files.readAllLines(Paths.get(job))) {
      String[] p = l.split("\t", -1);
      Address a = toAddr(Long.decode(p[1]));
      if (p[0].equals("D")) { wanted.add(a); continue; }
      if (p[0].equals("L")) { try { createLabel(a, p[2], true, SourceType.USER_DEFINED); } catch (Exception e) { } continue; }
      try {
        Function f = fm.getFunctionAt(a);
        if (f == null) f = fm.createFunction(p[2], a, new AddressSet(a, a.add(3)), SourceType.USER_DEFINED);
        if (p[3].equals("?")) continue;
        DataType ret;
        if (p[3].startsWith("by address ")) {       // through x8: a structure too big for registers
          DataType in = type(p[3].substring(11));
          StructureDataType r = new StructureDataType("R_" + p[3].substring(11), Math.max(64, in == null ? 0 : in.getLength()));
          if (in instanceof Structure) for (DataTypeComponent c : ((Structure) in).getDefinedComponents())
            r.replaceAtOffset(c.getOffset(), c.getDataType(), c.getLength(), c.getFieldName(), null);
          ret = r;
        } else ret = type(p[3]);
        if (ret == null) ret = Undefined8DataType.dataType;
        List<Variable> ps = new ArrayList<>();
        if (!p[4].isEmpty()) ps.add(new ParameterImpl("this", type(p[4] + "*"), currentProgram));
        boolean ok = true;
        int i = 0;
        if (!p[5].isEmpty()) for (String t : p[5].split(";")) {
          DataType d = type(t);
          if (d == null || d.getLength() <= 0) { ok = false; break; }
          ps.add(new ParameterImpl("a" + (++i), d, currentProgram));
        }
        if (!ok) { println("no signature: " + p[2] + " " + p[5]); continue; }
        f.updateFunction(null, new ReturnParameterImpl(ret, currentProgram), ps,
          Function.FunctionUpdateType.DYNAMIC_STORAGE_FORMAL_PARAMS, true, SourceType.USER_DEFINED);
      } catch (Exception e) { println("no signature: " + p[2] + ": " + e); }
    }
    DecompInterface di = new DecompInterface();
    DecompileOptions o = new DecompileOptions();
    o.setMaxWidth(9000);
    di.setOptions(o);
    di.openProgram(currentProgram);
    try (Writer w = Files.newBufferedWriter(Paths.get(job + ".out"))) {
      for (Address a : wanted) {
        DecompileResults r = di.decompileFunction(fm.getFunctionAt(a), 30, monitor);
        w.write("//==== " + a.getOffset() + "\n");
        w.write(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "FAILED " + r.getErrorMessage() + "\n");
      }
    }
  }
}
