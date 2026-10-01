#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    RECT16 clip;
    s16 ofs[2];
    RECT16 tw;
    u16 tpage;
    u8 dtd, dfe, isbg;
    u8 r0, g0, b0;
    u8 pad[0x5C - 0x1C];
} DrawEnv;

typedef struct {
    u8 pad0[0x84];
    u8 bufIndex;                        // double-buffer index 0/1
    u8 pad85;
    u8 r, g, b;
    u8 pad89[3];
    DrawEnv env[2];
} Obj;

extern void ClearImage_801089F0(RECT16 *, s32, s32, s32);
extern void DrawSync_8010886C(s32);

void Banana_DispSetBgColor_801012B0(Obj *o, s32 r, s32 g, s32 b) {
    o->r = r;
    o->g = g;
    o->b = b;
    o->env[0].r0 = o->r;
    o->env[0].g0 = o->g;
    o->env[0].b0 = o->b;
    o->env[1].r0 = o->r;
    o->env[1].g0 = o->g;
    o->env[1].b0 = o->b;
}
