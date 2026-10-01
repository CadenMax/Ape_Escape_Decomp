#include "ctx.h"

typedef struct {
    s32 unk0; // 0x00
    u8 r0;                              // SPRT r0
    u8 g0;                              // SPRT g0
    u8 b0;                              // SPRT b0
    u8 unk7; // 0x07
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    u8 u0;                              // SPRT u0
    u8 v0;                              // SPRT v0
    s16 clut;                           // SPRT clut
    s16 w;                              // SPRT w
    s16 h;                              // SPRT h
} SubA;

typedef struct {
    SubA buf0;                          // sprite for buffer 0
    SubA buf1;                          // sprite for buffer 1 (copy of buf0)
} StructA;

typedef struct {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
} SubB;

typedef struct {
    SubB buf0;                          // DR_MODE for buffer 0
    SubB buf1;                          // DR_MODE for buffer 1 (copy of buf0)
} StructB;

typedef struct {
    u16 x;                              // screen x
    u16 y;                              // screen y
    u16 w;                              // width
    u16 h;                              // height
    u16 u;                              // texture u
    u16 v;                              // texture v
    s16 tpage;                          // texture page, for SetDrawMode
    u16 clut;                           // CLUT
} Entry;

extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern Entry D_8013832C_bannerTable[];
extern StructA D_80141D30_bannerSprites;
extern StructB D_80140518_bannerDrawMode;

extern void func_80128098(StructA *);
extern void func_80127FD8(StructA *, s32);
extern void func_80128008(StructA *, s32);
extern void func_80128148(StructB *, s32, s32, s32, s32);

void Ski_StepMessages_80102624(s16 active) {
    s16 i;
    u8 *p;
    Entry *e;
    u16 t0;
    u16 t2;
    u16 t4;
    u16 t6;
    u16 t8;
    u16 tA;
    u16 tE;

    if (active == 0) {
        return;
    }
    if (D_8015DA08_messageTimers[0] == 0) {
        return;
    }
    D_8015DA08_messageTimers[0]--;
    if ((D_8015DA08_messageTimers[0] & 0x3FFF) == 0) {
        D_8015DA08_messageTimers[0] = 0;
    }
    if (D_8015DA08_messageTimers[0] != 0) {
        if (D_8015DA08_messageTimers[2] == 0) {
            return;
        }
        if ((D_8015DA08_messageTimers[0] & 0x3FFF) >= 0x41) {
            return;
        }
    }

    for (i = 0; i < 6; i += 2) {
        D_8015DA08_messageTimers[i] = D_8015DA08_messageTimers[i + 2];
        D_80144E60_messageX[i] = D_80144E60_messageX[i + 2];
        D_80144E70_messageY[i] = D_80144E70_messageY[i + 2];
        D_80155920_messageText[i] = D_80155920_messageText[i + 2];
    }
    D_8015DA08_messageTimers[i] = 0;

    p = D_80155920_messageText[0];
    if (p[0] != 0x1F) {
        return;
    }

    e = &D_8013832C_bannerTable[p[1]];
    D_80144E60_messageX[0] = e->x;
    D_80144E70_messageY[0] = e->y;

    t0 = e->x;
    t2 = e->y;
    t4 = e->w;
    t6 = e->h;
    t8 = e->u;
    tA = e->v;
    tE = e->clut;

    func_80128098(&D_80141D30_bannerSprites);
    func_80127FD8(&D_80141D30_bannerSprites, 0);
    func_80128008(&D_80141D30_bannerSprites, 1);

    D_80141D30_bannerSprites.buf0.r0 = 0x80;
    D_80141D30_bannerSprites.buf0.g0 = 0x80;
    D_80141D30_bannerSprites.buf0.b0 = 0x80;
    D_80141D30_bannerSprites.buf0.x0 = t0;
    D_80141D30_bannerSprites.buf0.y0 = t2;
    D_80141D30_bannerSprites.buf0.w = t4;
    D_80141D30_bannerSprites.buf0.h = t6;
    D_80141D30_bannerSprites.buf0.u0 = t8;
    D_80141D30_bannerSprites.buf0.v0 = tA;
    D_80141D30_bannerSprites.buf0.clut = tE;

    func_80128148(&D_80140518_bannerDrawMode, 0, 0, e->tpage, 0);

    D_80141D30_bannerSprites.buf1 = D_80141D30_bannerSprites.buf0;
    D_80140518_bannerDrawMode.buf1 = D_80140518_bannerDrawMode.buf0;
}
