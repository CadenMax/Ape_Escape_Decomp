// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

void Ski_RenderTextToVram_801011A0(Sprt *spr, s16 x, s16 y, u8 *str) {
    RECT rc;
    s16 cx = x;
    u8 *p = str;
    s16 n = 0;
    s16 i;
    s32 c;
    Sprt *s;

    while (1) {
        c = *p++ - 0x20;
        if (c < 0) {
            break;
        }

        rc.x = (c & 0xF) * 2 + 0x140;
        rc.y = (u32)(c & 0x70) >> 1;
        rc.w = 2;
        rc.h = 8;
        MoveImage(&rc, cx / 4 + 0x140, y);
        cx += 8;
        n++;
        DrawSync(0);
    }

    for (i = 0; i < 2; i++) {
        s = &spr[i];
        SetSprt(s);
        SetShadeTex(s, 1);
        s->u0 = x;
        s->v0 = y;
        s->w = n * 8;
        s->h = 8;
        s->clut = D_80140366_textClut;
    }
}
