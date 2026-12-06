| Opcode | GLideN64 reference file:line | Ours (`src/gbi_decode.c`) | Result |
|---|---|---|---|
| 0x01 VTX | `F3DEX2.cpp:48-53` | `gbi_decode.c:124-132`; n bits 12-19, end index 1-7 | same |
| 0x05 TRI1 | `F3DEX2.cpp:59-64` | `gbi_decode.c:136`; indices bits 17/9/1 of w0 | same |
| 0x06 TRI2 | `F3DEX2.cpp:209-211` (registered), `F3DEX.cpp:32-39` shared tri2 handler | `gbi_decode.c:137`; indices in both words | same (field layout) |
| 0x07 QUAD (local name TRI4) | `F3DEX2.cpp:165-175` (second triangle is independent indices in w1) | `gbi_decode.c:138`; first and second triplet from respective words | fixed; prior incorrectly formed second triplet from a/c plus one w1 vertex |
| 0xDE DL | `F3D.cpp:85-98` | `gbi_decode.c:137`; push flag at w0 bits 16-23, target w1 | same |
| 0xDF ENDDL | `F3D.cpp:218-221` | `gbi_decode.c:138`; return from call or stop | same |
| 0xDA MTX | `F3DEX2.cpp:17-20`; stack behavior `gSP.cpp:157-192` | `gbi_decode.c:140-144`; low byte xor PUSH; bounded 32-entry stack skips/counts overflow | fixed; prior field and overflow behavior wrong |
| 0xD8 POPMTX | `F3DEX2.cpp:76-79`; `gSP.cpp:1596-1607` | `gbi_decode.c:145`; num = w1 >> 6, invalid underflow leaves depth unchanged | same |
| 0xD9 GEOMETRYMODE | `F3DEX2.cpp:138-141` | `gbi_decode.c:146`; `(mode & (w0 & 0xffffff)) | w1` | fixed; prior used clear mask |
| 0xD7 TEXTURE | `F3DEX2.cpp:115-122` | `gbi_decode.c:147`; on/tile/levels in w0, scale in w1 | same |
| 0xDB MOVEWORD | `F3DEX2.cpp:81-112` | `gbi_decode.c:148-153`; idx bits 16-23, low-16 offset; SEGMENT/PERSPNORM/NUMLIGHT/CLIP | fixed; earlier only SEGMENT |
| 0xDC MOVEMEM | `F3DEX2.cpp:22-46`; gbi.h DMA2P layout | `gbi_decode.c:154-161`; index low byte; viewport address w1 | fixed; earlier ignored |
| 0xE2 SETOTHERMODE_L | `F3DEX2.cpp:131-136` | `gbi_decode.c:162`; length/off and merge | same |
| 0xE3 SETOTHERMODE_H | `F3DEX2.cpp:124-129` | `gbi_decode.c:163`; length/off and merge | same |
| 0xEF SETOTHERMODE | `RDP.cpp:163-167` | `gbi_decode.c:164`; 24-bit w0 and w1 | same |
| 0xFC SETCOMBINE | `RDP.cpp:46-50` | `gbi_decode.c:165`; lower 24 bits/w1 | same |
| 0xFA SETPRIMCOLOR | `RDP.cpp:60-68` | `gbi_decode.c:166`; color w1 and LOD fraction low w0 | same |
| 0xFB SETENVCOLOR | `RDP.cpp:52-58` | `gbi_decode.c:167`; RGBA bytes in w1 | same |
| 0xF8 SETFOGCOLOR | `RDP.cpp:79-85` | `gbi_decode.c:168`; RGBA bytes in w1 | same |
| 0xF9 SETBLENDCOLOR | `RDP.cpp:71-77` | `gbi_decode.c:169`; RGBA bytes in w1 | same |
| 0xF7 SETFILLCOLOR | `RDP.cpp:87-90` | `gbi_decode.c:170`; bytes in w1 | same |
| 0xFD SETTIMG | `RDP.cpp:38-44` | `gbi_decode.c:171`; fmt/siz in w0, address w1 | same |
| 0xF5 SETTILE | `RDP.cpp:103-117` | `gbi_decode.c:172`; tile params split w0/w1 | same |
| 0xF3 LOADBLOCK, 0xF4 LOADTILE, 0xF0 LOADTLUT | `RDP.cpp:119-160` | `gbi_decode.c:173`; track tile image/TLUT range | same for tracked address/size subset |
| 0xF2 SETTILESIZE | `RDP.cpp:145-152` | `gbi_decode.c:174`; tile w1[24:26], coords | same |
| 0xFF SETCIMG | `RDP.cpp:25-31` | `gbi_decode.c:175`; fmt/siz/width w0, address w1 | same |
| 0xFE SETZIMG | `RDP.cpp:33-36` | `gbi_decode.c:176`; address w1 | same |
| 0xED SETSCISSOR | `RDP.cpp:175-182` | `gbi_decode.c:177`; ul in w0, lr in w1 | same (mode ignored by callback) |
| 0xF6 FILLRECT | `RDP.cpp:92-101` | `gbi_decode.c:178`; ul in w1 and lr in w0, 10-bit quarter-pixel fields | fixed; previous word/order and field widths wrong |
| 0xE4 TEXRECT, 0xE5 TEXRECTFLIP | `RDP.cpp:295-330` | `gbi_decode.c:179-195`; bounds w1=UL/w0=LR, tile w1, halfword params | fixed; previous UL/LR order wrong |
| 0xE1, 0xF1, 0xE6-0xE9, 0x00, 0xDD, 0x03-0x04, 0xD0-0xD6, 0xC0-0xCF (ignored subset) | RDP table `RDP.cpp:385-451`; F3DEX2 table `F3DEX2.cpp:185-212` | `gbi_decode.c:195`; ignored/no-op cases | not audited for full semantic coverage |

Note: the F3DEX2 two-triangle opcode 0x06 reuses the F3DEX `F3DEX_Tri2` handler. The reference registration and our bit extraction agree for the supported pair of triangles. This is an audit of the decoder's handled subset, not a claim to implement every reference command.
