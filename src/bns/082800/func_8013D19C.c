#include "ctx.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} EntA;

typedef struct EntB {
    s16 pad[11];
    s16 unk16;
    s16 pad2[4];
} EntB;

typedef struct EntC {
    s16 unk0;
    s16 unk2;
    s16 pad[10];
} EntC;

extern u8 D_800EC410[];
extern EntB *D_800B4E24;

s32 func_8013D19C(EntA *arg0) {
    s16 temp;
    EntC *ptr;
    u8 *p;

    p = D_800EC410;
    arg0->unk6 = 0;
    ptr = &(*(EntC **)(p + 0x8228))[arg0->unk8];
    if (ptr->unk2 == 0) {
        arg0->unk2 = 0;
    } else {
        arg0->unk2 = 2;
        temp = arg0->unkC;
        if (temp >= 0) {
            D_800B4E24[temp].unk16 = 0;
        }
    }
    return 0;
}
