#include "ctx.h"

typedef struct S38 {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1E];
} S38;

typedef struct S18 {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} S18;

typedef struct S20 {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x8];
} S20;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg0;

typedef struct BigStruct {
    u8 pad0[0x8214];
    S38 *unk8214;
    u8 pad8218[0x10];
    S18 *unk8228;
} BigStruct;

extern BigStruct D_800EC410;
extern s16 D_800AFB04;
extern S20 *D_800B4E24;

extern void func_80015CE8(S20 *, s16, S38 *);

s32 func_801437B4(Arg0 *arg0, s32 arg1, S38 *arg2) {
    s32 temp_a0;
    s32 temp_v1;
    S38 *var_a2;
    S18 *sp;

    var_a2 = arg2;
    temp_a0 = arg0->unk4;
    if (temp_a0 >= 0) {
        var_a2 = D_800EC410.unk8214 + temp_a0;
    }
    sp = D_800EC410.unk8228 + arg0->unk8;
    if ((sp->unk2 == 1) || (D_800AFB04 == 1)) {
        temp_v1 = arg0->unkA;
        arg0->unk2 = 1;
        if (temp_v1 == 0) {
            D_800B4E24[arg0->unkC].unk16 = 0;
            if (arg0->unk4 >= 0) {
                var_a2->unk18 |= 0x8000;
            }
        } else if (temp_v1 == 2) {
            func_80015CE8(&D_800B4E24[arg0->unkC], arg0->unkE, var_a2);
        }
    } else {
        arg0->unk2 = 0;
        if (arg0->unkA == 1) {
            D_800B4E24[arg0->unkC].unk16 = 0;
        }
    }
    return 0;
}
