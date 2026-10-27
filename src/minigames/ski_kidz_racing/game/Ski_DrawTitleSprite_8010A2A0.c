// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#define DECLARES_D_801404D0_courseRanks
#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

// Declared as `u16 D_801404D0_courseRanks[]` (ski.h declares `s16 D_801404D0_courseRanks[3]`): the shipped code in this
// file needs it.
extern u16 D_801404D0_courseRanks[];

void Ski_DrawTitleSprite_8010A2A0(void) {
    u32 *t;

    t = D_801403A4_curOt + 0x43E;
    AddPrim(t, &D_80142BE0_titleSprites[D_801403D0_bufIdx]);
    AddPrim(t, &D_80142BC8_titleDrawModes[D_801403D0_bufIdx]);
}

// draws one of three rank sprites when D_801404D0_courseRanks[idx] & 7 is below 3
void Ski_DrawCourseRank_8010A30C(Sprt *o, s16 x, s16 y, s16 idx) {
    u16 *p;
    s16 k;
    s32 u;
    s16 clut;

    p = &D_801404D0_courseRanks[idx];
    k = *p & 7;
    if (k < 3) {
        u = k * 40 + 0x80;
        clut = k + 0x78E0;
        SetSprt(o);
        SetSemiTrans(o, 0);
        SetShadeTex(o, 1);
        o->r0 = 0x80;
        o->g0 = 0x80;
        o->b0 = 0x80;
        o->w = 0x28;
        o->u0 = u;
        o->v0 = 0xC0;
        o->x0 = x;
        o->y0 = y;
        o->h = 0x20;
        o->clut = clut;
        AddPrim(D_801403A4_curOt + 0x43E, o);
    }
}
