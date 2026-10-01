#include "ctx.h"
#include "sprt.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern s16 D_800BCE3E_bgmIndex;
extern void Ski_StopAllSE_8011F424(void);
extern void func_8012C4F8(s32);
extern void Ski_StartLoopSE_80112354(void);
extern s32 Ski_PlayBGM_8011E9FC(s32);
extern void func_80128098(Sprt *);
extern void func_80127FD8(Sprt *, s32);
extern void func_80128008(Sprt *, s32);
extern void func_80125560(Rect *, s32, s32);
extern void func_801251F4(s32);

void Ski_PlayMenuBGM_8010A094(void) {
    if (D_800BCE3E_bgmIndex == 0) {
        Ski_StopAllSE_8011F424();
        func_8012C4F8(0);
        Ski_StartLoopSE_80112354();
        Ski_PlayBGM_8011E9FC(1);
    }
}

void func_8010A0D4(Sprt *o, s16 x, s16 y, s16 w, s32 h, u16 u, u16 v, s32 clut) {
    func_80128098(o);
    func_80127FD8(o, 0);
    func_80128008(o, 1);
    o->r0 = 0x80;
    o->g0 = 0x80;
    o->b0 = 0x80;
    o->x0 = x;
    o->y0 = y;
    o->w = w;
    o->h = h;
    o->u0 = u;
    o->v0 = v;
    o->clut = clut;
}

s16 func_8010A190(s16 x, s16 y, u8 *str) {
    Rect r;
    s16 count;
    s32 d;

    count = 0;
    for (;;) {
        d = *str++ - 0x20;
        if (d >= 0) {
            r.x = ((d & 0xF) << 1) + 0x140;
            r.y = ((u32)d & 0x70) >> 1;
            r.w = 2;
            r.h = 8;
            func_80125560(&r, x / 4 + 0x140, y);
            x += 8;
            count++;
            func_801251F4(0);
        } else {
            break;
        }
    }
    return count;
}
