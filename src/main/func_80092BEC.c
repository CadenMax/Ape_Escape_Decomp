#include "ctx.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Struct92BEC;

typedef struct {
    /* 0x00 */ char pad0[0x10];
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ char pad16[6];
    /* 0x1C */ MATRIX *unk1C;
} Model92BEC;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Struct92BEC_Out;

typedef struct {
    char pad0[0x812E];
    u16 unk812E;
} StructEC410;

extern StructEC410 D_800EC410;
extern s32 D_800EC2C8;
extern Model92BEC *D_800B4E24;

extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Sound_PlaySEAt_80087AF8(s32, Struct92BEC_Out *);
extern void func_80091E04(s16, Struct92BEC_Out *, s32);

s32 func_80092BEC(Struct92BEC *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    Struct92BEC_Out sp40;
    s32 value;

    sp10.vz = 0;
    sp10.vy = 0;
    sp10.vx = 0;

    switch (arg0->unk2) {
    case 0:
        arg0->unk6++;
        if (arg0->unkA < (s16) arg0->unk6) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            value = arg0->unkE / 2;
        } else {
            value = (-arg0->unkE / 2) * func_8002FC40(((s16) arg0->unk6 << 11) / arg0->unkA) / 4096;
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unkA < (s16) arg0->unk6) {
            arg0->unk2 = 0;
            arg0->unk6 = 0;
            value = -arg0->unkE / 2;
        } else {
            value = (arg0->unkE / 2) * func_8002FC40(((s16) arg0->unk6 << 11) / arg0->unkA) / 4096;
        }
        break;
    }

    if (arg0->unkC >= 0) {
        if (arg0->unk8 == 0) {
            sp10.vx = value;
        } else {
            sp10.vz = value;
        }
        func_8002FCE0(&sp10, &sp20);
        sp10.vx = 0;
        sp10.vy = arg0->unk12;
        sp10.vz = 0;
        func_800300D0(&sp20, &sp10, &sp18);
        sp40.unk0 = D_800B4E24[arg0->unkC].unk10 + sp18.vx;
        sp40.unk2 = D_800B4E24[arg0->unkC].unk12 + sp18.vy;
        sp40.unk4 = D_800B4E24[arg0->unkC].unk14 + sp18.vz;
        sp40.unk6 = arg0->unk10;
        sp40.unk8 = arg0->unk10;
        sp40.unkA = arg0->unk10;
        func_80091E04(4, &sp40, arg0->unk10);
        *D_800B4E24[arg0->unkC].unk1C = sp20;
        if (arg0->unk6 == arg0->unkA / 2) {
            if (D_800EC410.unk812E == 0x3C) {
                if (D_800EC2C8 < -0xB00) {
                    Sound_PlaySEAt_80087AF8(0xB4, &sp40);
                }
            } else if (D_800EC410.unk812E == 0x17) {
                Sound_PlaySEAt_80087AF8(0xB2, &sp40);
            }
        }
    }
    return 0;
}
