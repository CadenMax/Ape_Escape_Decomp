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

extern UnkBE8 D_80144BE8_bossCtl;
extern UnkMtx D_800F48B0;
extern u8 D_80144394_coreScale[];

extern s32 SpecterLand_Boss2_DrawPart_8013D1FC(Actor *, u8 *, s32);
extern void func_800300D0(UnkMtx *, u8 *, u16 *);

void SpecterLand_Boss2_DrawCore_801420BC(Actor *arg0) {
    s32 color;
    s32 x;

    if (D_80144BE8_bossCtl.unk20 != 0) {
        return;
    }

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
            color = 0x808000 | ((x * 8) + 0x80);
            break;
        case 1:
            color = (((x * 8) + 0x80) << 16) | ((x + 0x80) << 8) | 0x80;
            break;
        }
    } else if (arg0->unk8E == 2) {
        x = D_80144BE8_bossCtl.unk12 & 0xF;
        if (x >= 8) {
            x = 0xF - x;
        }
        color = (x << 4) | 0x10000;
    } else if (arg0->unk8E < 2) {
        x = D_80144BE8_bossCtl.unk12 & 7;
        if (x >= 4) {
            x = 7 - x;
        }
        color = (x << 5) | 0x10000;
    }

    if (SpecterLand_Boss2_DrawPart_8013D1FC(arg0, D_80144394_coreScale, color) != 0) {
        return;
    }

    func_800300D0(&D_800F48B0, arg0->unk10 + 0x800, &arg0->unk74);
    arg0->unk74 += D_800F48B0.tx;
    arg0->unk76 += D_800F48B0.ty;
    arg0->unk78 += D_800F48B0.tz;
    func_800300D0(&D_800F48B0, arg0->unk10 + 0x750, &arg0->unk7C);
    arg0->unk7C += D_800F48B0.tx;
    arg0->unk7E += D_800F48B0.ty;
    arg0->unk80 += D_800F48B0.tz;
}
