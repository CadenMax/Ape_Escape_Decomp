// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"
#include "libetc.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

void Ski_PlayMenuBGM_8010A094(void) {
    if (D_80140376_bgmIndex == 0) {
        Ski_StopAllSE_8011F424();
        VSync(0);
        Ski_StartLoopSE_80112354();
        Ski_PlayBGM_8011E9FC(1);
    }
}

void Ski_InitSprt_8010A0D4(Sprt *o, s16 x, s16 y, s16 w, s32 h, u16 u, u16 v, s32 clut) {
    SetSprt(o);
    SetSemiTrans(o, 0);
    SetShadeTex(o, 1);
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

s16 Ski_CopyTextToVram_8010A190(s16 x, s16 y, u8 *str) {
    RECT r;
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
            MoveImage(&r, x / 4 + 0x140, y);
            x += 8;
            count++;
            DrawSync(0);
        } else {
            break;
        }
    }

    return count;
}
