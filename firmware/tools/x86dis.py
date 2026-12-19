import sys,pefile,capstone as c
pe=pefile.PE('dl/win/x/DJMT1UpdateProgram.exe'); ib=pe.OPTIONAL_HEADER.ImageBase
d=open('dl/win/x/DJMT1UpdateProgram.exe','rb').read()
def off(va):
    for s in pe.sections:
        a=ib+s.VirtualAddress
        if a<=va<a+s.SizeOfRawData: return va-a+s.PointerToRawData
imps={}
for e in pe.DIRECTORY_ENTRY_IMPORT:
    for i in e.imports: imps[i.address]=(e.dll.decode()+'!'+(i.name.decode() if i.name else str(i.ordinal)))
def strat(va):
    o=off(va)
    if o is None: return ''
    b=d[o:o+64]
    if b[1:2]==b'\0' and 32<=b[0]<127:
        s=b.decode('utf-16le','ignore').split('\0')[0]
    else: s=b.split(b'\0')[0].decode('latin1')
    return repr(s[:50]) if len(s)>=3 and all(32<=ord(ch)<127 for ch in s) else ''
start=int(sys.argv[1],16); n=int(sys.argv[2],16)
md=c.Cs(c.CS_ARCH_X86,c.CS_MODE_32)
import re
for i in md.disasm(d[off(start):off(start)+n],start):
    note=''
    for m in re.findall(r'0x[0-9a-f]{6,8}',i.op_str):
        v=int(m,16)
        if v in imps: note+=' '+imps[v]
        else:
            s=strat(v)
            if s: note+=' '+s
    print(f'{i.address:08x}: {i.mnemonic:6} {i.op_str}{"   ;"+note if note else ""}')
