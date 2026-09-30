#include "ctx.h"

typedef struct Actor {
    u8 pad0[0x10];      /* 0x00 */
    u8 *unk10;          /* 0x10 */
    u8 pad14[0x14];     /* 0x14 */
    s32 unk28;          /* 0x28 */
    s32 unk2C;          /* 0x2C */
    u8 pad30[0x44];     /* 0x30 */
    u16 unk74;          /* 0x74 */
    u16 unk76;          /* 0x76 */
    u16 unk78;          /* 0x78 */
    u16 unk7A;          /* 0x7A */
    u16 unk7C;          /* 0x7C */
    u16 unk7E;          /* 0x7E */
    u16 unk80;          /* 0x80 */
    u8 pad82[0xC];      /* 0x82 */
    u8 unk8E;           /* 0x8E */
    u8 unk8F;           /* 0x8F */
    u8 pad90[0x8];
} Actor;

typedef struct UnkBE8 {
    u8 pad0[0x12];      /* 0x00 */
    u16 unk12;          /* 0x12 */
    s8 unk14;           /* 0x14 */
    u8 unk15;           /* 0x15 */
    u8 unk16;           /* 0x16 */
    u8 pad17[5];        /* 0x17 */
    u8 unk1C;           /* 0x1C */
    u8 unk1D;           /* 0x1D */
    u8 pad1E[2];        /* 0x1E */
    u8 unk20;           /* 0x20 */
} UnkBE8;

typedef struct UnkMtx {
    u8 pad0[0x14];      /* 0x00 */
    u16 tx;             /* 0x14 */
    u16 txh;            /* 0x16 */
    u16 ty;             /* 0x18 */
    u16 tyh;            /* 0x1A */
    u16 tz;             /* 0x1C */
    u16 tzh;            /* 0x1E */
} UnkMtx;

typedef struct V8 {
    u16 a, b, c, d;
} V8;

extern UnkBE8 D_80144BE8_bossCtl;
extern u16 D_80144BFA;
extern UnkMtx D_800F48B0[];
extern UnkMtx D_800F4810;
extern u8 D_80143D00_partScale[];
extern Actor D_801444F8_bossParts1[];

extern s32 SpecterLand_Boss2_DrawPart_8013D1FC(Actor *, u8 *, s32);
extern void func_800300D0(UnkMtx *, u8 *, u16 *);

void SpecterLand_Boss2_UpdatePart_8013DD44(Actor *arg0) {
    s32 color;
    s32 x;
    UnkMtx *m;
    u8 *base;

    if (D_80144BE8_bossCtl.unk14 != 0) {
        if (D_80144BE8_bossCtl.unk16 == 0) {
            arg0->unk2C -= D_80144BE8_bossCtl.unk14;
        } else {
            arg0->unk28 -= D_80144BE8_bossCtl.unk14;
        }
        D_80144BE8_bossCtl.unk14 += D_80144BE8_bossCtl.unk15;
        D_80144BE8_bossCtl.unk15 += 8;
        if (D_80144BE8_bossCtl.unk14 > 0) {
            D_80144BE8_bossCtl.unk14 = 0;
        }
    }

    color = 0;
    if (D_80144BE8_bossCtl.unk1C != 0) {
        x = D_80144BE8_bossCtl.unk12 & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }
        switch (D_80144BE8_bossCtl.unk1D) {
        case 0:
            color = (((x * 12) + 1) << 16) | ((x * 3) << 10) | (x << 4);
            break;
        case 1:
            color = (x << 20) | ((x * 3) << 10) | ((x * 8) + 1);
            break;
        }
    } else if (arg0->unk8E == 2 && arg0->unk8F != 2) {
        x = D_80144BE8_bossCtl.unk12 & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }
        color = (x << 4) | 0x10000;
    } else if (arg0->unk8E < 2) {
        x = D_80144BFA & 7;
        if (x >= 4) {
            x = 7 - x;
        }
        color = (x << 5) | 0x10000;
    }

    if (SpecterLand_Boss2_DrawPart_8013D1FC(arg0, D_80143D00_partScale, color) != 0) {
        return;
    }

    if (arg0 == &D_801444F8_bossParts1[0] || arg0 == &D_801444F8_bossParts1[1] || arg0 == &D_801444F8_bossParts1[4] || arg0 == &D_801444F8_bossParts1[5]) {
        func_800300D0(&D_800F4810, arg0->unk10 + 0x50, &arg0->unk74);
        arg0->unk74 += D_800F4810.tx;
        arg0->unk76 += D_800F4810.ty;
        arg0->unk78 += D_800F4810.tz;
        *(V8 *)&arg0->unk7C = *(V8 *)&arg0->unk74;
    } else if (arg0 == &D_801444F8_bossParts1[2] || arg0 == &D_801444F8_bossParts1[3]) {
        m = D_800F48B0;
        base = arg0->unk10;
        func_800300D0(m, base + 0x340, &arg0->unk74);
        arg0->unk74 += m->tx;
        arg0->unk76 += m->ty;
        arg0->unk78 += m->tz;
        m += 3;
        func_800300D0(m, base + 0x480, &arg0->unk7C);
        arg0->unk7C += m->tx;
        arg0->unk7E += m->ty;
        arg0->unk80 += m->tz;
    }
}
