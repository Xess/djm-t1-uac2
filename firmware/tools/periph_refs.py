import capstone as c, struct, collections, sys, re
img=open('fw/DJMT1MAIN_v300_flash.bin','rb').read()
md=c.Cs(c.CS_ARCH_SH, c.CS_MODE_SH2A|c.CS_MODE_BIG_ENDIAN)
regions=[(0,0x20000),(0x50000,0x90000),(0xd0000,0xf0000)]
refs=collections.defaultdict(list)
for a,b in regions:
    off=a
    while off<b:
        ins=next(md.disasm(img[off:off+4],off),None)
        if ins is None: off+=2; continue
        v=None
        if ins.mnemonic=='movi20':
            imm=int(ins.op_str.split(',')[0].lstrip('#'),0)&0xFFFFF
            v=imm|0xFFF00000 if imm&0x80000 else imm
        elif ins.mnemonic=='mov.l' and re.match(r'^0x[0-9a-f]+,r\d+$',ins.op_str):
            la=int(ins.op_str.split(',')[0],16)
            if la+4<=len(img): v=struct.unpack('>I',img[la:la+4])[0]
        if v is not None: refs[v].append(off)
        off+=ins.size
import json
json.dump({hex(k):[hex(x) for x in v] for k,v in refs.items()},open('evidence/const_refs.json','w'))
pages=collections.Counter()
for k,v in refs.items():
    if k>=0xFFFC0000: pages[k&0xFFFFFF00]+=len(v)
for k,n in sorted(pages.items()):
    if n>=2: print(hex(k),n)
big=collections.Counter()
for k,v in refs.items():
    if 0x0C000000<=k<0x10000000: big['SDRAM 0x0Cxxxxxx']+=len(v)
    if 0x1C000000<=k<0x1D000000 or 0x3C000000<=k<0x3D000000: big['largeRAM 0x1C/0x3C']+=len(v)
    if 0x00000000<k<0x00100000: big['flash 0x00xxxxxx']+=len(v)
    if 0x20000000<=k<0x20100000: big['flash mirror 0x20xxxxxx']+=len(v)
    if 0x04000000<=k<0x08000000: big['CS1 0x04-07']+=len(v)
    if 0x08000000<=k<0x0C000000: big['CS2 0x08-0B']+=len(v)
    if 0x10000000<=k<0x1C000000: big['CS4-6 0x10-1B']+=len(v)
print(big)
