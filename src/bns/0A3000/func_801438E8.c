#include "ctx.h"

typedef struct Unk56 {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1E];
} Unk56;

typedef struct Unk24 {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} Unk24;

typedef struct Unk32 {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Unk32;

typedef struct Cmd {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Cmd;

typedef struct Big800EC410 {
    u8 pad0[0x8214];
    Unk56 *unk8214;
    u8 pad8218[0x10];
    Unk24 *unk8228;
} Big800EC410;

extern Big800EC410 D_800EC410;
extern s16 D_800AFB04;
extern Unk32 *D_800B4E24;

extern void func_80015CE8(Unk32 *, s16);

s32 func_801438E8(Cmd *arg0, s32 arg1, Unk56 *arg2) {
    s32 temp;
    Unk24 *p;

    if (arg0->unk4 >= 0) {
        arg2 = &D_800EC410.unk8214[arg0->unk4];
    }
    if (arg0->unk2 == 0) {
        p = &D_800EC410.unk8228[arg0->unk8];
        if ((p->unk2 == 1) || (D_800AFB04 == 1)) {
            temp = arg0->unkA;
            arg0->unk2 = 1;
            if (temp == 0) {
                D_800B4E24[arg0->unkC].unk16 = 0;
                if (arg0->unk4 >= 0) {
                    arg2->unk18 |= 0x8000;
                }
            } else if (temp == 2) {
                func_80015CE8(&D_800B4E24[arg0->unkC], arg0->unkE);
            } else {
                D_800B4E24[arg0->unkC].unk16 = 0xFFFF;
            }
        }
    }
    return 0;
}
