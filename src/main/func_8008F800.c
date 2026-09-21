#include "ctx.h"

typedef struct Node {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[0x8];
} Node;

typedef struct Thing {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x14];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ u8 pad2A[0xE];
} Thing;

typedef struct Arg {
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
} Arg;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

extern Big D_800EC410;
extern Node *D_800B4E24;

extern s32 func_8008FBB0(Thing *, s16, s16);

s32 func_8008F800(Arg *arg0) {
    Thing *e;

    e = &D_800EC410.unk8214[arg0->unk4];
    e->unk24 = e->unk0;
    e->unk26 = e->unk2;
    e->unk28 = e->unk4;
    switch (arg0->unk8) {
    case 0:
    case 5:
        e->unk24 -= e->unk6;
        arg0->unkE = e->unk6 * 2;
        arg0->unk10 = e->unkA + 0x400;
        arg0->unk12 = e->unk6 * 2;
        break;
    case 1:
    case 4:
        e->unk24 += e->unk6;
        arg0->unkE = e->unk6 * 2;
        arg0->unk10 = e->unkA + 0x400;
        arg0->unk12 = e->unk6 * 2;
        break;
    case 2:
    case 7:
        e->unk28 += e->unkA;
        arg0->unkE = e->unk6 + 0x400;
        arg0->unk10 = e->unkA * 2;
        arg0->unk12 = e->unkA * 2;
        break;
    case 3:
    case 6:
        e->unk28 -= e->unkA;
        arg0->unkE = e->unk6 + 0x400;
        arg0->unk10 = e->unkA * 2;
        arg0->unk12 = e->unkA * 2;
        break;
    }
    if (arg0->unk0 == 1) {
        arg0->unk2 = 3;
        arg0->unk6 = 0;
    } else if (arg0->unkC == 0) {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk16 = 0;
        }
        arg0->unk6 = arg0->unk12;
        func_8008FBB0(e, arg0->unk8, arg0->unk12);
    }
    return 0;
}
