#include "ctx.h"

typedef struct Unk8013DDC4 {
    /* 0x00 */ char pad0[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ char pad2C[0x7E - 0x2C];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ char pad7F[0x86 - 0x7F];
    /* 0x86 */ s16 unk86;
} Unk8013DDC4;

typedef struct UnkD_80142320 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ s32 unk4;
} UnkD_80142320;

extern UnkD_80142320 D_80142320_bossCtl;
extern s32 D_80141D00_glowPhase;

extern s32 func_8002FB70(s16);
extern void FinalGet_BossDraw_8013DB94(Unk8013DDC4 *, s32 *, s32);

void FinalGet_BossDrawScaled_8013DDC4(Unk8013DDC4 *arg0) {
    s32 sp[3];
    s32 saved;
    s32 v;
    s32 w;
    s16 ang;
    s32 a2;

    saved = arg0->unk28;
    if (D_80142320_bossCtl.unk1 < 0x14) {
        sp[0] = 0x1CCC;
        sp[1] = 0x1CCC;
        sp[2] = 0x1CCC;
        if (D_80142320_bossCtl.unk1 == 0x13) {
            sp[0] = 0x1800;
            sp[1] = 0x1800;
            sp[2] = 0x1800;
        } else if (D_80142320_bossCtl.unk1 == 2) {
            sp[0] = 0x2000 - (D_80142320_bossCtl.unk4 << 8);
            sp[1] = 0x2000 + (D_80142320_bossCtl.unk4 << 8);
            sp[2] = 0x2000 - (D_80142320_bossCtl.unk4 << 8);
        } else if (D_80142320_bossCtl.unk1 == 4) {
            w = (D_80142320_bossCtl.unk4 << 8) + 0x400;
            sp[0] = w;
            sp[1] = 0x8000 - (D_80142320_bossCtl.unk4 << 10);
            sp[2] = w;
        } else if (D_80142320_bossCtl.unk1 == 3) {
            if (D_80142320_bossCtl.unk4 >= 8) {
                return;
            }
            sp[0] = 0x2000 - (D_80142320_bossCtl.unk4 << 10);
            sp[2] = 0x2000 - (D_80142320_bossCtl.unk4 << 10);
            sp[1] = 0x2000 + (D_80142320_bossCtl.unk4 << 12);
        }
        ang = (arg0->unk86 + 0x44) % 0x1000;
        arg0->unk86 = ang;
        arg0->unk28 += func_8002FB70(ang) >> 6;
    } else {
        sp[0] = 0x1000;
        sp[1] = 0x1000;
        sp[2] = 0x1000;
    }

    a2 = 0;
    if (arg0->unk7E == 2) {
        v = D_80141D00_glowPhase & 0xF;
        if (v >= 8) {
            v = 0xF - v;
        }
        a2 = (v << 4) | 0x10000;
    } else if (arg0->unk7E < 2) {
        v = D_80141D00_glowPhase & 7;
        if (v >= 4) {
            v = 7 - v;
        }
        a2 = (v << 5) | 0x10000;
    }
    FinalGet_BossDraw_8013DB94(arg0, sp, a2);
    arg0->unk28 = saved;
    D_80141D00_glowPhase = (D_80141D00_glowPhase + 1) & 0xFF;
}
