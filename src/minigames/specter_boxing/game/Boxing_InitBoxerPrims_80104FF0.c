// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetDrawMode
#include "ctx.h"
#include "boxer.h"
#include "libgpu.h"
#include "boxing.h"

// Declared as taking p as BoxerDrMode * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int
// dfe, int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(BoxerDrMode *, s32, s32, s32, s32);

typedef struct UV {
    u8 u;
    u8 v;
} UV;

typedef union UVW {
    s16 w;
    UV b;
} UVW;

typedef struct TexUV {
    u16 tpage;
    u16 clut;
    u8 pad4[4];
    UVW uv[4];
} TexUV;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern TexUV D_80135F20_shadowTexUv; // the uv of D_80135EA0_textures[8]
extern TexUV D_80135F00_lowHealthEffectTexUv; // the uv of D_80135EA0_textures[6]

// also sets flags to 0x80 and health/maxHealth to 0x4000, and zeroes hitsTaken, gloveGapLevel/Sum, knockdowns, anim, animFrame and altBone2Index
void Boxing_InitBoxerPrims_80104FF0(Boxer *obj, s32 unusedArg) {
    s16 i;
    s16 j;
    TexUV *t;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    u8 unused[8];

    obj->flags = 0x80;
    obj->hitsTaken = 0;
    obj->maxHealth = 0x4000;
    obj->health = 0x4000;
    obj->gloveGapLevel = 0;
    obj->gloveGapSum = 0;
    obj->knockdowns = 0;
    obj->anim = 0;
    obj->animFrame = 0;
    obj->altBone2Index = 0;

    for (i = 0; i < 2; i++) {
        t = &D_80135F20_shadowTexUv;

        for (j = 0; j < 8; j++) {
            obj->shadow[i][j].code = (GPU_CODE_POLY_FT4 | GPU_CODE_SEMI_TRANS);
            obj->shadow[i][j].tag = 0x09000000;
            setRGB0(&obj->shadow[i][j], 0x50, 0x50, 0x50);
            { s32 w0 = t->uv[0].w;
            s32 w1 = (s16)((((t->uv[0].b.v + t->uv[3].b.v) << 7) & 0xFF00) | ((u32)(t->uv[0].b.u + t->uv[3].b.u) >> 1));
            *(s32 *)&obj->shadow[i][j].u0 = w0;
            *(s32 *)&obj->shadow[i][j].u1 = w1; }
            *(s32 *)&obj->shadow[i][j].u3 = t->uv[3].w;

            if (!(j & 1)) {
                *(s32 *)&obj->shadow[i][j].u2 = t->uv[1].w;
            } else {
                *(s32 *)&obj->shadow[i][j].u2 = t->uv[2].w;
            }

            obj->shadow[i][j].tpage = t->tpage;
            obj->shadow[i][j].clut = t->clut;
        }

        for (j = 0; j < 4; j++) {
            SetDrawMode(&obj->shadowMode[i][j], 0, 1, 0x15, 0);
        }

        t = &D_80135F00_lowHealthEffectTexUv;

        for (j = 0; j < 2; j++) {
            setlen(&obj->lowHealthEffect[i][j], 9);
            *(u16 *)&obj->lowHealthEffect[i][j].u0 = t->uv[0].w;
            *(u16 *)&obj->lowHealthEffect[i][j].u1 = t->uv[1].w;
            *(u16 *)&obj->lowHealthEffect[i][j].u2 = t->uv[2].w;
            *(u16 *)&obj->lowHealthEffect[i][j].u3 = t->uv[3].w;
            obj->lowHealthEffect[i][j].clut = t->clut + obj->slot;
            obj->lowHealthEffect[i][j].tpage = t->tpage;
            SetDrawMode(&obj->lowHealthEffectMode[i][j], 0, 1, 0x15, 0);
        }
    }

    for (i = 0; i < 2; i++) {
        setlen(&obj->healthBar[0][i], 3);
        setcode(&obj->healthBar[0][i], GPU_CODE_TILE);
        obj->healthBar[0][i].y0 = 0xE8;
        obj->healthBar[0][i].h = 6;
        obj->healthBar[1][i] = obj->healthBar[0][i];
        obj->healthBar[2][i] = obj->healthBar[1][i];
        obj->healthBar[3][i] = obj->healthBar[2][i];
        obj->healthBar[4][i] = obj->healthBar[3][i];
        obj->healthBar[4][i].w = 1;
        obj->healthBar[3][i].w = 1;
        setRGB0(&obj->healthBar[0][i], 0xF0, 0xFF, 0x40);
        setRGB0(&obj->healthBar[1][i], 0xE0, 0x40, 0);
        setRGB0(&obj->healthBar[2][i], 0xC8, 0, 0);
    }
}
