#include "ctx.h"

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} UnkArg;

typedef struct UnkB {
    u8  pad0[0x16];
    s16 unk16;
} UnkB;

typedef struct UnkGlobal {
    u8 pad0[0x8228];
    UnkB *unk8228;
} UnkGlobal;

extern UnkGlobal D_800EC410;
extern s32 func_8008FD10(s16, UnkArg *);

s32 func_8013EDA0(UnkArg *arg0) {
    UnkB *temp;

    temp = D_800EC410.unk8228 + arg0->unk8;
    if (temp->unk16 > arg0->unkA) {
        func_8008FD10(arg0->unkE, arg0);
        func_8008FD10(arg0->unk10, arg0);
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
