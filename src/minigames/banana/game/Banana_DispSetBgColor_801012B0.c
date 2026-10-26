#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b);
extern void DrawSync_8010886C(s32);

void Banana_DispSetBgColor_801012B0(BananaDisp *o, s32 r, s32 g, s32 b) {
    o->r = r;
    o->g = g;
    o->b = b;
    o->drawEnv[0].r0 = o->r;
    o->drawEnv[0].g0 = o->g;
    o->drawEnv[0].b0 = o->b;
    o->drawEnv[1].r0 = o->r;
    o->drawEnv[1].g0 = o->g;
    o->drawEnv[1].b0 = o->b;
}
