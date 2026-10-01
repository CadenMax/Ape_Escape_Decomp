#include "ctx.h"

typedef struct {
    u8 pad0[0x85];
    u8 clearBg;                         // auto-clear flag, copied into both DRAWENV.isbg
    u8 pad86[0xA4 - 0x86];
    u8 drawEnv0IsBg;                    // drawEnv[0].isbg (DRAWENV +0x18, LIBGPU.H)
    u8 padA5[0x100 - 0xA5];
    u8 drawEnv1IsBg;                    // drawEnv[1].isbg (DRAWENV +0x18, LIBGPU.H)
} Obj;

void Banana_DispSetClearBg_80101294(Obj *o, u8 f) {
    u8 v = (f != 0);

    o->clearBg = v;
    o->drawEnv0IsBg = v;
    o->drawEnv1IsBg = o->clearBg;
}
