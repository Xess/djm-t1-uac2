// Sets up DJM-T1 v3.00 memory map for one of two "views" (main or emergency).
// Usage: -postScript DjmSetup.java main|emergency
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.database.mem.FileBytes;
import ghidra.program.model.symbol.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class DjmSetup extends GhidraScript {
    Memory mem; FileBytes fb; AddressSpace sp;
    Address A(long a){ return sp.getAddress(a & 0xffffffffL); }
    void initBlk(String name,long addr,long off,long len,boolean x) throws Exception {
        MemoryBlock b = mem.createInitializedBlock(name, A(addr), fb, off, len, false);
        b.setRead(true); b.setWrite(true); b.setExecute(x);
    }
    void uninit(String name,long addr,long len,boolean vol) throws Exception {
        MemoryBlock b = mem.createUninitializedBlock(name, A(addr), len, false);
        b.setRead(true); b.setWrite(true); b.setVolatile(vol);
    }
    public void run() throws Exception {
        String view = getScriptArgs().length>0 ? getScriptArgs()[0] : "main";
        mem = currentProgram.getMemory(); sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        fb = mem.getAllFileBytes().get(0);
        MemoryBlock flash = mem.getBlock(A(0)); flash.setName("flash_cs0"); flash.setExecute(true);
        mem.createByteMappedBlock("flash_mirror_nc", A(0x20000000L), A(0), 0x100000, false).setExecute(true);
        // copies done by boot loader @0x4000
        initBlk("sdram_vectors", 0x0C002000L, 0x0, 0x800, false);
        initBlk("sdram_excstubs", 0x0C003000L, 0x1800, 0x800, true);
        initBlk("retram_code", 0xFFFF8000L, 0x3F000, 0x290, true);
        if (view.equals("main")) {
            initBlk("sdram_main_stub", 0x0C000000L, 0x40000, 0x1000, true);
            initBlk("sdram_main_text", 0x0C050000L, 0x50000, 0x6D96C-0x50000, true);
            initBlk("sdram_main_ro", 0x0C06D96CL, 0x6D96C, 0x80874-0x6D96C, false);
            initBlk("sdram_main_data", 0x0C080874L, 0x80874, 0x80F06-0x80874, false);
            uninit("sdram_main_bss", 0x0C081000L, 0x0C0E0000L-0x0C081000L, false);
            uninit("hsram_lo", 0xFFF80000L, 0x1600, false);
            initBlk("hsram_main_code", 0xFFF81600L, 0xE4000, 0xEC4D8-0xE4000, true);
        } else {
            initBlk("sdram_emerg_stub", 0x0C000000L, 0x5000, 0x1000, true);
            initBlk("sdram_emerg_text", 0x0C020000L, 0xE000, 0x1DCA0-0xE000, true);
            initBlk("sdram_emerg_ro", 0x0C02FCA0L, 0x1DCA0, 0x1E448-0x1DCA0, false);
            initBlk("sdram_emerg_data", 0x0C030448L, 0x1E448, 0x1EB10-0x1E448, false);
            uninit("sdram_emerg_bss", 0x0C031000L, 0x0C100000L-0x0C031000L, false);
            uninit("hsram_lo", 0xFFF80000L, 0x1700, false);
            initBlk("hsram_emerg_code", 0xFFF81700L, 0x6000, 0x9124-0x6000, true);
            initBlk("hsram_emerg_d1", 0xFFF84824L, 0x9124, 0x9188-0x9124, false);
            initBlk("hsram_emerg_d2", 0xFFF84888L, 0x9188, 0x91B8-0x9188, false);
        }
        // remaining HSRAM, fill gaps
        long[] hs = {0xFFF80000L, 0xFFF90000L};
        for (long a = hs[0]; a < hs[1]; ) {
            MemoryBlock b = mem.getBlock(A(a));
            if (b != null) { a = b.getEnd().getOffset()+1; continue; }
            long e = a; while (e < hs[1] && mem.getBlock(A(e))==null) e += 4;
            uninit("hsram_"+Long.toHexString(a), a, e-a, false); a = e;
        }
        uninit("periph_lo", 0xFFFC0000L, 0xFFFF8000L-0xFFFC0000L, true);
        uninit("retram_rest", 0xFFFF8290L, 0x4000-0x290, false);
        uninit("periph_hi", 0xFFFFC000L, 0x4000, true);
        // register labels
        SymbolTable st = currentProgram.getSymbolTable();
        File csv = new File("/workspace/djm-t1/tools/sh7203_regs.csv");
        BufferedReader br = new BufferedReader(new FileReader(csv)); String line; br.readLine(); int n=0;
        while ((line = br.readLine()) != null) {
            String[] p = line.split(","); long a = Long.decode(p[0]);
            if (mem.getBlock(A(a)) != null) { st.createLabel(A(a), p[1], SourceType.USER_DEFINED); n++; }
        }
        println("labels: " + n);
        // entry points
        String[][] ents = view.equals("main") ?
            new String[][]{{"0x20000800","boot_reset"},{"0x20004000","boot_loader"},{"0x0C000000","main_stub"},{"0x0C058692","main_entry"},{"0x00000b44","boot_select_mode"},{"0x20002000","boot_hwinit"}} :
            new String[][]{{"0x20000800","boot_reset"},{"0x20004000","boot_loader"},{"0x0C000000","emerg_stub"},{"0x0C022F32","emerg_entry"},{"0x00000b44","boot_select_mode"}};
        for (String[] e : ents) { Address a = A(Long.decode(e[0])); st.createLabel(a, e[1], SourceType.USER_DEFINED); disassemble(a); createFunction(a, e[1]); }
        // exception vector targets from VBR table (0x0C002000)
        for (int i=4;i<256;i++){ long t = mem.getInt(A(0x0C002000L+4*i)) & 0xffffffffL; Address ta=A(t); if (mem.getBlock(ta)!=null && mem.getBlock(ta).isExecute()) { disassemble(ta);} }
    }
}
