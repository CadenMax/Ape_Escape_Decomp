#include "ctx.h"

typedef struct Big {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[0x4];
    u16 unk812E;
} Big;

extern Big D_800EC410;
extern u16 D_800B397C;
extern s16 D_800B397A;

extern s32 func_80097798(s16, s16);

s32 func_800979DC(void) {
    switch (D_800EC410.unk812E) {
    case 98:
        D_800EC410.unk812E = 2;
        D_800EC410.unk8128 = 10;
        break;
    case 92:
        D_800EC410.unk812E = 6;
        D_800EC410.unk8128 = 8;
        break;
    case 93:
        D_800EC410.unk812E = 15;
        D_800EC410.unk8128 = 10;
        break;
    case 94:
        D_800EC410.unk812E = 20;
        D_800EC410.unk8128 = 8;
        break;
    case 95:
        D_800EC410.unk812E = D_800B397C;
        if (func_80097798(D_800B397C, D_800B397A) == 3) {
            D_800EC410.unk8128 = 0x12;
        } else {
            D_800EC410.unk8128 = 0xA;
        }
        break;
    case 96:
        D_800EC410.unk812E = 30;
        D_800EC410.unk8128 = 10;
        break;
    case 97:
        D_800EC410.unk812E = 53;
        D_800EC410.unk8128 = 8;
        break;
    }
    return 0;
}
