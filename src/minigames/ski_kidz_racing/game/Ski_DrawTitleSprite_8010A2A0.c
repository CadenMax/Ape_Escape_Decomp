#include "ctx.h"
#include "sprt.h"

extern u8 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern Sprt D_80142BE0_titleSprites[];
extern DrMode D_80142BC8_titleDrawModes[];
extern u16 D_801404D0_courseRanks[];
extern void func_80127F58(u8 *, void *);
extern void func_80128098(Sprt *);
extern void func_80127FD8(Sprt *, s32);
extern void func_80128008(Sprt *, s32);

void Ski_DrawTitleSprite_8010A2A0(void) {
    u8 *t;

    t = D_801403A4_curOt + 0x10F8;
    func_80127F58(t, &D_80142BE0_titleSprites[D_801403D0_bufIdx]);
    func_80127F58(t, &D_80142BC8_titleDrawModes[D_801403D0_bufIdx]);
}

void func_8010A30C(Sprt *o, s16 x, s16 y, s16 idx) {
    u16 *p;
    s16 k;
    s32 u;
    s16 clut;

    p = &D_801404D0_courseRanks[idx];
    k = *p & 7;
    if (k < 3) {
        u = k * 40 + 0x80;
        clut = k + 0x78E0;
        func_80128098(o);
        func_80127FD8(o, 0);
        func_80128008(o, 1);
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
        func_80127F58(D_801403A4_curOt + 0x10F8, o);
    }
}
