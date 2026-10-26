// banana.h: MINI3.EXE's game (src/minigames/banana): the objects its functions share.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef BANANA_H
#define BANANA_H

#include "libgpu.h"

// The display object (0x170 bytes): two ordering tables and the draw / display environments of the double buffer.
// The Banana_Disp* functions take it first, like a C++ object (its vtable pointer is the last word).
typedef struct BananaDisp {
    u32 ot[2][16];          // 0x000 two 16-entry ordering tables, [0] at +0, [1] at +0x40
    u32 *curOt;             // 0x080 ordering table being filled this frame (ot[bufIndex])
    u8 bufIndex;            // 0x084 double-buffer index 0/1 (Banana_DispGetBufIndex_80101444 returns it)
    u8 clearBg;             // 0x085 auto-clear flag, copied into both DRAWENV.isbg
    u8 r;                   // 0x086 background colour
    u8 g;                   // 0x087
    u8 b;                   // 0x088
    u8 pad89[3];
    DRAWENV drawEnv[2];     // 0x08C DRAWENV per buffer
    DISPENV dispEnv[2];     // 0x144 DISPENV per buffer
    void (*vtable)();       // 0x16C C++ vtable pointer (D_80100000_dispVtable)
} BananaDisp;

#endif // BANANA_H
