import sys
img=open('fw/DJMT1MAIN_v300_flash.bin','rb').read()
def walk(a,total):
    o=a; out=[]
    while o<a+total:
        L=img[o]; t=img[o+1]; d=img[o:o+L]
        if L==0: break
        s='  +%03x len=%d type=0x%02x %s'%(o-a,L,t,d.hex(' '))
        if t==4: s+='   <INTERFACE #%d alt %d eps=%d class=%02x/%02x/%02x>'%(d[2],d[3],d[4],d[5],d[6],d[7])
        if t==5:
            att=d[3]; typ=['ctrl','iso','bulk','intr'][att&3]; sync=['none','async','adaptive','sync'][(att>>2)&3]
            mps=d[4]|d[5]<<8
            s+='   <EP 0x%02x %s %s %s wMaxPacket=%d (mult %d) bInterval=%d>'%(d[2],'IN' if d[2]&0x80 else 'OUT',typ,sync if typ=='iso' else '',mps&0x7ff,(mps>>11)&3,d[6])
        if t==0x24: s+='   <class-specific interface>'
        if t==0x25: s+='   <class-specific endpoint>'
        if t==0x21: s+='   <HID descriptor, report len %d>'%(d[7]|d[8]<<8)
        out.append(s); o+=L
    return out
for base,label in ((0x1e5e4,'copy A (emergency/app @0x0E000 region)'),(0x80aa4,'copy B (main app @0x50000, SDRAM 0x0C080AA4)')):
    print('=== %s at flash 0x%05x'%(label,base))
    d=img[base:base+18]; print('DEVICE: bcdUSB=%04x class=%02x mps0=%d VID=%04x PID=%04x bcdDevice=%04x iMfr=%d iProd=%d iSer=%d nCfg=%d'%(d[2]|d[3]<<8,d[4],d[7],d[8]|d[9]<<8,d[10]|d[11]<<8,d[12]|d[13]<<8,d[14],d[15],d[16],d[17]))
    q=img[base+18:base+28]; print('DEVICE_QUALIFIER:',q.hex(' '),'(present => high-speed capable)')
    c1=base+28
    for n in range(2):
        tot=img[c1+2]|img[c1+3]<<8
        print('CONFIG #%d at 0x%05x wTotalLength=%d attrs=0x%02x maxpower=%d'%(n,c1,tot,img[c1+7],img[c1+8]))
        print('\n'.join(walk(c1+9,tot-9)))
        c1+=tot
