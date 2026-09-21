#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x1E];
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
} Arg;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

typedef struct Node {
    u8 pad0[0x12];
    u16 unk12;
    u8 pad14[0x2];
    u16 unk16;
    u8 pad18[0x8];
} Node;

extern Big D_800EC410;
extern Node *D_800B4E24;

extern s32 func_8008EC38(Thing *, s16, s16 *);
extern void func_8008EBC4(Thing *);

s32 func_8008F19C(Arg *arg0) {
    Thing *e;

    e = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 3:
        if (func_8008EC38(e, 1, &arg0->unkE) != 0) {
            arg0->unk2 = 5;
        }
        break;
    case 5:
        arg0->unk6 += 0x20;
        if (arg0->unk6 == 0x80) {
            func_8008EBC4(e);
        }
        if (arg0->unk6 > e->unk8) {
            arg0->unk6 = e->unk8;
            if (arg0->unk0 == 1) {
                arg0->unk2 = 0;
            } else {
                arg0->unk2 = 1;
            }
            if (e->unkE >= 0) {
                D_800B4E24[e->unkE].unk16 = 0;
            }
        } else {
            e->unk2 -= 0x20;
            if (e->unkE >= 0) {
                D_800B4E24[e->unkE].unk12 -= 0x20;
            }
        }
        break;
    case 0:
        if (func_8008EC38(e, 1, &arg0->unkE) == 0) {
            arg0->unk2 = 2;
            if (e->unkE >= 0) {
                D_800B4E24[e->unkE].unk16 = 0xFFFF;
            }
        }
        break;
    case 2:
        arg0->unk6 -= 0x20;
        if (arg0->unk6 == (e->unk8 / 32 - 4) * 32) {
            func_8008EBC4(e);
        }
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (arg0->unk0 == 1) {
                arg0->unk2 = 3;
            } else {
                arg0->unk2 = 4;
            }
        } else {
            e->unk2 += 0x20;
            if (e->unkE >= 0) {
                D_800B4E24[e->unkE].unk12 += 0x20;
            }
        }
        break;
    case 1:
    case 4:
        break;
    }
    return 0;
}
