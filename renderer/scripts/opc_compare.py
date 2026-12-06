import collections,struct,sys,zlib
rom=open(sys.argv[1],'rb').read(); n=0x3666; table=struct.unpack('>%dI'%n,rom[0x5188:0x5188+n*4]); ops=collections.Counter(); tris=0; vtx=0
for i in range(n-1):
    if table[i]&15: continue
    start=0x12B24+(table[i]>>6); size=(table[i+1]>>6)-(table[i]>>6)
    if size<=0: continue
    raw=rom[start:start+size]; b=None
    for skip in (0,2,4,6,8):
        try: b=zlib.decompressobj(-15).decompress(raw[skip:]); break
        except Exception: pass
    if not b or b[:4]!=b'\0\0\0\x0b' or len(b)<20: continue
    dl=struct.unpack('>i',b[12:16])[0]
    if dl<=0 or dl+8>len(b): continue
    count=struct.unpack('>i',b[dl:dl+4])[0]
    if count<0 or dl+8+count*8>len(b): continue
    for k in range(count):
        w0,w1=struct.unpack_from('>II',b,dl+8+k*8); op=w0>>24; ops[op]+=1
        if op==1: vtx+=(w0>>12)&255
        elif op==5: tris+=1
        elif op==6: tris+=2
print('survey totals',sum(ops.values()),tris,vtx)
for op,c in sorted(ops.items()): print('%02X %d'%(op,c))
