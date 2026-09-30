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

void FinalGet_BossDrawScaled_8013DDC4(Unk8013DDC4 *self) {
    s32 scale[3];
    s32 savedY;
    s32 phase;
    s32 w;
    s16 ang;
    s32 color;

    savedY = self->unk28;
    if (D_80142320_bossCtl.unk1 < 0x14) {
        scale[0] = 0x1CCC;
        scale[1] = 0x1CCC;
        scale[2] = 0x1CCC;
        if (D_80142320_bossCtl.unk1 == 0x13) {
            scale[0] = 0x1800;
            scale[1] = 0x1800;
            scale[2] = 0x1800;
        } else if (D_80142320_bossCtl.unk1 == 2) {
            scale[0] = 0x2000 - (D_80142320_bossCtl.unk4 << 8);
            scale[1] = 0x2000 + (D_80142320_bossCtl.unk4 << 8);
            scale[2] = 0x2000 - (D_80142320_bossCtl.unk4 << 8);
        } else if (D_80142320_bossCtl.unk1 == 4) {
            w = (D_80142320_bossCtl.unk4 << 8) + 0x400;
            scale[0] = w;
            scale[1] = 0x8000 - (D_80142320_bossCtl.unk4 << 10);
            scale[2] = w;
        } else if (D_80142320_bossCtl.unk1 == 3) {
            if (D_80142320_bossCtl.unk4 >= 8) {
                return;
            }
            scale[0] = 0x2000 - (D_80142320_bossCtl.unk4 << 10);
            scale[2] = 0x2000 - (D_80142320_bossCtl.unk4 << 10);
            scale[1] = 0x2000 + (D_80142320_bossCtl.unk4 << 12);
        }
        ang = (self->unk86 + 0x44) % 0x1000;
        self->unk86 = ang;
        self->unk28 += func_8002FB70(ang) >> 6;
    } else {
        scale[0] = 0x1000;
        scale[1] = 0x1000;
        scale[2] = 0x1000;
    }

    color = 0;
    if (self->unk7E == 2) {
        phase = D_80141D00_glowPhase & 0xF;
        if (phase >= 8) {
            phase = 0xF - phase;
        }
        color = (phase << 4) | 0x10000;
    } else if (self->unk7E < 2) {
        phase = D_80141D00_glowPhase & 7;
        if (phase >= 4) {
            phase = 7 - phase;
        }
        color = (phase << 5) | 0x10000;
    }
    FinalGet_BossDraw_8013DB94(self, scale, color);
    self->unk28 = savedY;
    D_80141D00_glowPhase = (D_80141D00_glowPhase + 1) & 0xFF;
}
