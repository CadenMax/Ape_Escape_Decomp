#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Box;

typedef struct {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x7A - 0x30];
    u8 unk7A;
    u8 unk7B[0x250 - 0x7B];
} Ent;

extern Ent D_800E55C0_monkeys[8];

s32 func_80094F3C(Box *arg0) {
    s32 i;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].unk7A == 4) {
            if (abs(D_800E55C0_monkeys[i].unk2C - arg0->unk4) < arg0->unkA) {
                if (abs(D_800E55C0_monkeys[i].unk24 - arg0->unk0) < arg0->unk6) {
                    y = D_800E55C0_monkeys[i].unk28;
                    if (y >= arg0->unk2 - arg0->unk8 - 0x10 && y < arg0->unk2) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
