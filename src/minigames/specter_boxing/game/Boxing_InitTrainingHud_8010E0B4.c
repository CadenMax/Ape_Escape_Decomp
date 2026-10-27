// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80168CB0_lastPowerNum
#define DECLARES_D_80168AD8_hitsNum
#define DECLARES_D_801687C0_bestPowerNum
#define DECLARES_D_80168E88_bestHitsNum
#include "ctx.h"
#include "libgpu.h"
#include "mini2_sprt.h"
#include "boxing.h"

// Declared as `BoxingNumber D_80168CB0_lastPowerNum` (boxing.h declares `BoxingNumber D_80168CB0_lastPowerNum[]`): the
// shipped code in this file needs it.
extern BoxingNumber D_80168CB0_lastPowerNum;

// Declared as `BoxingNumber D_80168AD8_hitsNum` (boxing.h declares `BoxingNumber D_80168AD8_hitsNum[]`): the shipped
// code in this file needs it.
extern BoxingNumber D_80168AD8_hitsNum;

// Declared as `BoxingNumber D_801687C0_bestPowerNum` (boxing.h declares `BoxingNumber D_801687C0_bestPowerNum[]`): the
// shipped code in this file needs it.
extern BoxingNumber D_801687C0_bestPowerNum;

// Declared as `BoxingNumber D_80168E88_bestHitsNum` (boxing.h declares `BoxingNumber D_80168E88_bestHitsNum[]`): the
// shipped code in this file needs it.
extern BoxingNumber D_80168E88_bestHitsNum;

// Boxing_RunGame calls this for every mode, not only training
void Boxing_InitTrainingHud_8010E0B4(void) {
    s16 i;
    Tex *t;
    u8 code;
    s16 xv;
    s16 yv;
    s16 zv;
    u32 tag;

    i = 0;
    t = D_80135EA0_textures;

    for (; i < 2; i++) {
        D_80168C20_gaugeNeedlePoly[i].code = GPU_CODE_POLY_G4;
        D_80168C20_gaugeNeedlePoly[i].tag = 0x08000000;
        D_80168C68_bestPowerNeedlePoly[i] = D_80168C20_gaugeNeedlePoly[i];
        D_80168C20_gaugeNeedlePoly[i].r0 = 0x6D;
        D_80168C20_gaugeNeedlePoly[i].g0 = 0xDB;
        D_80168C20_gaugeNeedlePoly[i].b0 = 0;
        D_80168C20_gaugeNeedlePoly[i].r1 = 0x6D;
        D_80168C20_gaugeNeedlePoly[i].g1 = 0xDB;
        D_80168C20_gaugeNeedlePoly[i].b1 = 0;
        D_80168C20_gaugeNeedlePoly[i].r2 = 0x43;
        D_80168C20_gaugeNeedlePoly[i].g2 = 0x86;
        D_80168C20_gaugeNeedlePoly[i].b2 = 0;
        D_80168C20_gaugeNeedlePoly[i].r3 = 0x6D;
        D_80168C20_gaugeNeedlePoly[i].g3 = 0xDB;
        D_80168C20_gaugeNeedlePoly[i].b3 = 0;
        D_80168C68_bestPowerNeedlePoly[i].r0 = 0xB5;
        D_80168C68_bestPowerNeedlePoly[i].g0 = 0;
        D_80168C68_bestPowerNeedlePoly[i].b0 = 0;
        D_80168C68_bestPowerNeedlePoly[i].r1 = 0xB5;
        D_80168C68_bestPowerNeedlePoly[i].g1 = 0;
        D_80168C68_bestPowerNeedlePoly[i].b1 = 0;
        D_80168C68_bestPowerNeedlePoly[i].r2 = 0x39;
        D_80168C68_bestPowerNeedlePoly[i].g2 = 0;
        D_80168C68_bestPowerNeedlePoly[i].b2 = 0;
        D_80168C68_bestPowerNeedlePoly[i].r3 = 0xB5;
        D_80168C68_bestPowerNeedlePoly[i].g3 = 0;
        D_80168C68_bestPowerNeedlePoly[i].b3 = 0;
        zv = 0xE0;
        yv = 0xC4;
        SetDrawMode(&D_80168DF8_tex15DrawModes[i], 0, 0, t[15].tpage, 0);
        xv = 0x10;
        tag = 0x04000000;

        D_80168E38_gaugeDialSprites[i].code = code = (GPU_CODE_SPRT | GPU_CODE_SHADE_TEX);
        D_80168E38_gaugeDialSprites[i].tag = tag;
        D_80168E38_gaugeDialSprites[i].clut = t[16].clut;
        D_80168E38_gaugeDialSprites[i].x0 = xv;
        D_80168E38_gaugeDialSprites[i].y0 = 0x80;
        *(u16 *)&D_80168E38_gaugeDialSprites[i].u0 = t[16].uv0;
        D_80168E38_gaugeDialSprites[i].w = 0x40;
        D_80168E38_gaugeDialSprites[i].h = 0x40;

        D_80168E60_lastPowerPanel[i].code = code;
        D_80168E60_lastPowerPanel[i].tag = tag;
        D_80168E60_lastPowerPanel[i].clut = t[16].clut + 1;
        D_80168E60_lastPowerPanel[i].x0 = xv;
        D_80168E60_lastPowerPanel[i].y0 = yv;
        *(u16 *)&D_80168E60_lastPowerPanel[i].u0 = t[16].uv0 + 0x40;
        D_80168E60_lastPowerPanel[i].w = 0x48;
        D_80168E60_lastPowerPanel[i].h = 0x18;

        D_80168E10_hitsPanel[i].code = code;
        D_80168E10_hitsPanel[i].tag = tag;
        D_80168E10_hitsPanel[i].clut = t[16].clut + 2;
        D_80168E10_hitsPanel[i].x0 = xv;
        D_80168E10_hitsPanel[i].y0 = zv;
        *(u16 *)&D_80168E10_hitsPanel[i].u0 = t[16].uv0 + 0x1840;
        D_80168E10_hitsPanel[i].w = 0x48;
        D_80168E10_hitsPanel[i].h = 0x18;
        SetDrawMode(&D_80168908_tex16DrawModes[i], 0, 0, t[16].tpage, 0);

        D_80168AB0_newRecordSprites[i].code = code;
        D_80168AB0_newRecordSprites[i].tag = tag;
        D_80168AB0_newRecordSprites[i].clut = t[16].clut + 3;
        D_80168AB0_newRecordSprites[i].x0 = 0xF4;
        D_80168AB0_newRecordSprites[i].y0 = 0xAC;
        *(u16 *)&D_80168AB0_newRecordSprites[i].u0 = t[16].uv0 + 0x3040;
        D_80168AB0_newRecordSprites[i].w = 0x3A;
        D_80168AB0_newRecordSprites[i].h = 0x11;

        D_80168948_bestPowerPanel[i] = D_80168E60_lastPowerPanel[i];
        D_80168948_bestPowerPanel[i].x0 = 0xE8;
        D_80168948_bestPowerPanel[i].y0 = yv;
        D_80168920_bestHitsPanel[i] = D_80168E10_hitsPanel[i];
        D_80168920_bestHitsPanel[i].x0 = 0xE8;
        D_80168920_bestHitsPanel[i].y0 = zv;
        // dead resets: keep loop.c from hoisting the five constants out of the loop; needed for the byte match
        code = 0; tag = 0; xv = 0; yv = 0; zv = 0;
    }

    Boxing_InitNumber_8010DC20(&D_80168CB0_lastPowerNum, 0);
    Boxing_InitNumber_8010DC20(&D_80168AD8_hitsNum, 0);
    Boxing_InitNumber_8010DC20(&D_801687C0_bestPowerNum, 0);
    Boxing_InitNumber_8010DC20(&D_80168E88_bestHitsNum, 0);
    Boxing_ResetTrainingStats_8010DD78();
}
