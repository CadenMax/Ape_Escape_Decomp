#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

extern s16 D_8015DA08_messageTimers[];
extern s16 D_80144E60_messageX[];
extern s16 D_80144E70_messageY[];
extern u8 *D_80155920_messageText[];
extern SkiBanner D_8013832C_bannerTable[];
extern SPRT D_80141D30_bannerSprites[];
extern DR_MODE D_80140518_bannerDrawMode[];

extern void SetSprt(SPRT *);
extern void SetSemiTrans(SPRT *, s32);
extern void SetShadeTex(SPRT *, s32);
extern void SetDrawMode(DR_MODE *, s32, s32, s32, s32);

void Ski_StepMessages_80102624(s16 active) {
    s16 i;
    u8 *p;
    SkiBanner *e;
    u16 spriteX;
    u16 spriteY;
    u16 spriteW;
    u16 spriteH;
    u16 spriteU;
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

    spriteX = e->x;
    spriteY = e->y;
    spriteW = e->w;
    spriteH = e->h;
    spriteU = e->u;
    tA = e->v;
    tE = e->clut;

    SetSprt(D_80141D30_bannerSprites);
    SetSemiTrans(D_80141D30_bannerSprites, 0);
    SetShadeTex(D_80141D30_bannerSprites, 1);

    D_80141D30_bannerSprites[0].r0 = 0x80;
    D_80141D30_bannerSprites[0].g0 = 0x80;
    D_80141D30_bannerSprites[0].b0 = 0x80;
    D_80141D30_bannerSprites[0].x0 = spriteX;
    D_80141D30_bannerSprites[0].y0 = spriteY;
    D_80141D30_bannerSprites[0].w = spriteW;
    D_80141D30_bannerSprites[0].h = spriteH;
    D_80141D30_bannerSprites[0].u0 = spriteU;
    D_80141D30_bannerSprites[0].v0 = tA;
    D_80141D30_bannerSprites[0].clut = tE;

    SetDrawMode(D_80140518_bannerDrawMode, 0, 0, e->tpage, 0);

    D_80141D30_bannerSprites[1] = D_80141D30_bannerSprites[0];
    D_80140518_bannerDrawMode[1] = D_80140518_bannerDrawMode[0];
}
