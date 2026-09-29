#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 pad00[0x5E];
    u16 unk5E;
    s16 unk60;
    u8 pad62[0x2];
    s16 unk64;
    u8 pad66[0x1A];
    u8 unk80;
    u8 pad81[0x63];
} Unk800E6A20;

typedef struct Unk8013E1C4 {
    u8 pad00[0x5C];
    s16 unk5C;
    u8 pad5E[0x16];
    s32 unk74;
    u8 pad78[0x7];
    s8 unk7F;
    u8 unk80;
    u8 pad81[0x7];
    u16 *unk88;
    u8 pad8C[0x14];
    s16 unkA0;
    u8 padA2[0xE];
    s16 unkB0;
    u8 padB2[0x18];
    s8 unkCA;
    u8 padCB[0x15];
    u32 unkE0;
} Unk8013E1C4;

extern Unk800E6A20 D_800E6A20_zako[];

extern s32 func_80057160(Unk8013E1C4 *, s32, s32);
extern void func_80051EB8(Unk8013E1C4 *, s32);
extern void func_8013DED0(Unk8013E1C4 *);
extern void Obj_TurnToward_8005687C(Unk8013E1C4 *, s32, s32, s32, s32);
extern void func_8013DEFC(Unk8013E1C4 *, s32);
extern void func_8005698C(Unk8013E1C4 *);
extern void Obj_PlaySE_80055424(Unk8013E1C4 *, s32);
extern s32 Obj_Countdown_800558AC(Unk8013E1C4 *, s32);
extern void func_8013DF80(Unk8013E1C4 *);

void func_8013E174(Unk8013E1C4 *arg0, s32 arg1, s32 arg2) {
    Unk800E6A20 *temp_s2;
    s32 temp_s1;

    temp_s2 = &D_800E6A20_zako[arg0->unkCA];
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0;
        arg0->unkB0 = 0x1000;
        arg0->unkE0 |= 0x2000;
        arg0->unk74 = func_80057160(arg0, 6, 0x47);
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0];
        arg0->unkE0 |= 8;
    }
    if (temp_s2->unk5E == 1) {
        func_80051EB8(arg0, 0);
        return;
    }
    func_8013DED0(arg0);
    temp_s1 = arg0->unk80;
    switch (temp_s1) {
    case 1:
        Obj_TurnToward_8005687C(arg0, temp_s2->unk60, temp_s2->unk64, 0, arg0->unkB0);
        func_8013DEFC(arg0, 0);
        if (temp_s2->unk80 == 4) {
            arg0->unk80 = 2;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[2];
            func_8005698C(arg0);
            Obj_PlaySE_80055424(arg0, 0x54);
        }
        break;
    case 2:
        func_8013DEFC(arg0, 1);
        if (temp_s2->unk80 != 4) {
            arg0->unk80 = 3;
            arg0->unk7F = temp_s1;
            arg0->unk5C = arg0->unk88[4];
            Obj_Countdown_800558AC(arg0, 0x1E);
        }
        break;
    case 3:
        func_8005698C(arg0);
        func_8013DF80(arg0);
        func_8013DEFC(arg0, 1);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0];
        }
        break;
    }
}
