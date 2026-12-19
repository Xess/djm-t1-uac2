import capstone as c, sys, struct
img=open('fw/DJMT1MAIN_v300_flash.bin','rb').read()
md=c.Cs(c.CS_ARCH_SH, c.CS_MODE_SH2A|c.CS_MODE_BIG_ENDIAN)
start=int(sys.argv[1],16); n=int(sys.argv[2])
off=start; cnt=0
while cnt<n and off<len(img):
    got=False
    for i in md.disasm(img[off:off+4], off):
        extra=''
        import re
        if i.mnemonic in ('mov.l','mov.w') and re.match(r'^0x[0-9a-f]+,r\d+$',i.op_str):
            a=int(i.op_str.split(',')[0],16)
            if i.mnemonic=='mov.l' and a+4<=len(img): extra='   ; =0x%08x'%struct.unpack('>I',img[a:a+4])[0]
            elif a+2<=len(img): extra='   ; =0x%04x'%struct.unpack('>H',img[a:a+2])[0]
        if i.mnemonic=='movi20':
            imm=int(i.op_str.split(',')[0].lstrip('#'),0)&0xFFFFF
            extra='   ; =0x%08x'%((imm|0xFFF00000) if imm&0x80000 else imm)
        print('%06x: %-8s %s%s'%(off,i.mnemonic,i.op_str,extra)); off+=i.size; got=True; break
    if not got: print('%06x: .word 0x%04x'%(off,struct.unpack('>H',img[off:off+2])[0])); off+=2
    cnt+=1
