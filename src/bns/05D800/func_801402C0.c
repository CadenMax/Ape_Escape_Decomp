#include "ctx.h"

typedef struct ElemA {
    u8 pad[0x38];
} ElemA;

typedef struct ElemB {
    u8 pad[0x16];
    s16 unk16;
} ElemB;

typedef struct Globals {
    u8 pad0[0x8214];
    ElemA *unk8214;
    u8 pad1[0x10];
    ElemB *unk8228;
} Globals;

typedef struct Ctl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Ctl;

extern Globals D_800EC410;

extern s32 func_800879B8(s32, s32);
extern s32 func_80087C0C(s32, s32, s32, ElemA *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern s32 func_801404B0(ElemA *, Ctl *);

s32 func_801402C0(Ctl *arg0) {
    ElemA *sp;
    ElemB *pb;
    s32 var_a1;
    u16 temp;

    var_a1 = 0;
    sp = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk8 >= 0) {
        pb = &D_800EC410.unk8228[arg0->unk8];
        var_a1 = pb->unk16;
    }

    switch (arg0->unk2) {
    case 0:
        temp = arg0->unk12;
        if (var_a1 < arg0->unk12) {
            arg0->unk2 = 2;
            arg0->unk12 = temp - arg0->unkE;
        } else {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unkC;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 - 1;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 2;
        }
        break;
    case 2:
        arg0->unk12 = arg0->unk12 - arg0->unkE;
        if (arg0->unk12 < var_a1) {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unkC;
            } else {
                arg0->unk2 = 0;
            }
        } else if (arg0->unk12 < 0) {
            arg0->unk12 = 0;
            arg0->unk2 = 0;
        }
        break;
    }

    if (arg0->unk12 != 0) {
        if (arg0->unk14 < 0) {
            arg0->unk14 = func_800879B8(1, 0x7F);
        } else {
            func_80087C0C(0x7F, arg0->unk14, 0x1000, sp);
        }
    } else {
        if (arg0->unk14 >= 0) {
            Sound_StopSE_80088144(0x7F, arg0->unk14);
            arg0->unk14 = -1;
        }
    }
    func_801404B0(sp, arg0);
    return 0;
}
