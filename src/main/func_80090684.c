#include "ctx.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg;

typedef struct Item {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[8];
    u16 unk18;
    s8 pad1A[4];
    s16 unk1E;
    s8 pad20[0x18];
} Item;

typedef struct Struct800EC410 {
    s8 pad0[0x8214];
    Item *unk8214;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8008FD10(s16, Arg *);
extern void func_80090F34(s16, s16, s16, s32);

s32 func_80090684(Arg *arg0) {
    Item *temp;
    s16 val;

    temp = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        temp->unk18 |= 0x8000;
        val = arg0->unkE;
        func_80090F34(temp->unkE, val, val, arg0->unk10);
    } else {
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 1;
        temp->unk18 |= 0x8000;
        val = arg0->unk10;
        func_80090F34(temp->unkE, val, arg0->unkE, val);
    }
    return 0;
}
