// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#define DECLARES_SetDrawMode
#include "ctx.h"
#include "mini2_sprt.h"
#include "ski.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

// Declared as taking p as DrMode * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(DrMode *, s32, s32, s32, s32);

void Ski_InitTitleSprite_80104B64(void) {
    s16 i;
    Sprt *p;

    for (i = 0; i < 2; i++) {
        p = &D_80142BE0_titleSprites[i];
        SetSprt(p);
        SetSemiTrans(p, 0);
        SetShadeTex(p, 1);
        p->clut = 0x7A58;
        p->x0 = 0xC;
        p->y0 = 0xB0;
        p->v0 = 0x40;
        p->w = 0x80;
        p->u0 = 0;
        p->h = 0x44;
        SetDrawMode(&D_80142BC8_titleDrawModes[i], 0, 0, 0x99, 0);
    }
}
