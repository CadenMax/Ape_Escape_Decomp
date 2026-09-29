#include "ctx.h"

typedef struct Thing {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[4];
    s16 unk1E;
    u8 pad20[6];
    s16 unk26;
    u8 pad28[0x10];
} Thing;

typedef struct Ctx {
    u8 pad[0x8214];
    Thing *unk8214;
} Ctx;

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

typedef struct UnkEnt {
    s8 pad0[0x18];
    s16 unk18;
    s8 pad_1A[6];
} UnkEnt;

extern Ctx D_800EC410;
extern UnkEnt *D_800B4E24;
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

s32 func_8013E52C(UnkArg *arg0) {
    Thing *a = &D_800EC410.unk8214[arg0->unk4];
    Thing *b = &D_800EC410.unk8214[arg0->unkA];

    switch (arg0->unk2) {
    case 0:
        if (a->unk1E >= 0 || b->unk1E >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x1000) {
            arg0->unk6 = 0x1000;
            arg0->unk2 = 2;
        }
        goto common;
    case 2:
        if (a->unk1E >= 0 || b->unk1E >= 0) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            arg0->unk2 = 3;
        }
        break;
    case 3:
        arg0->unk6 += arg0->unkC;
        if ((s16)arg0->unk6 > 0x2000) {
            arg0->unk6 = 0x2000;
            arg0->unk2 = 4;
            a->unk18 |= 0x8000;
            a = &D_800EC410.unk8214[arg0->unkA];
            a->unk18 |= 0x8000;
        }
    common:
        if (a->unkE >= 0) {
            D_800B4E24[a->unkE].unk18 = arg0->unk6;
        }
        a->unk8 = ((0x2000 - (s16)arg0->unk6) * a->unk26) / 0x2000;
        b->unk8 = ((0x2000 - (s16)arg0->unk6) * b->unk26) / 0x2000;
        break;
    case 4:
        break;
    }
    return 0;
}
