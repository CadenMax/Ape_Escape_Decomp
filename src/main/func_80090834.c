#include "ctx.h"

typedef struct Box90834 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 pad[0x38 - 0x14];
} Box90834;

typedef struct Struct250_90834 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x7A - 0x30];
    u8 unk7A;
    u8 pad7B[0x250 - 0x7B];
} Struct250_90834;

typedef struct Cam90834 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x70 - 0x30];
    s32 unk70;
} Cam90834;

typedef struct Big90834 {
    u8 pad0[0x8214];
    Box90834 *unk8214;
    u8 pad8218[0x828C - 0x8218];
    s16 unk828C;
} Big90834;

extern Cam90834 D_800EC2A0_player;
extern Cam90834 D_800F5AE0_rcCar;
extern Big90834 D_800EC410;
extern Struct250_90834 D_800E55C0_monkeys[8];

extern s32 func_800909FC(Box90834 *, s32, s32, s32);

s32 func_80090834(s32 arg0, Box90834 *arg1) {
    Box90834 *list;
    Box90834 *box;
    s32 i;
    s32 dx;
    s32 dz;

    if (func_800909FC(arg1, D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C) != 0) {
        return 1;
    }
    if (D_800F5AE0_rcCar.unk70 != 0) {
        if (func_800909FC(arg1, D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C) != 0) {
            return 1;
        }
    }

    i = D_800EC410.unk828C - 1;
    if (i >= 0) {
        list = D_800EC410.unk8214;
        do {
            box = &list[i];
            if (box->unk12 == 1) {
                dx = box->unk0 - arg1->unk0;
                if ((dx < 0 ? -dx : dx) < box->unk6 + arg1->unk6) {
                    dz = box->unk4 - arg1->unk4;
                    if ((dz < 0 ? -dz : dz) < box->unkA + arg1->unkA) {
                        if (box->unk2 >= arg1->unk2 - arg1->unk8 && arg1->unk2 >= box->unk2) {
                            return 1;
                        }
                    }
                }
            }
        } while (--i >= 0);
    }

    if (arg0 == 0) {
        return 0;
    }

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].unk7A == 4) {
            if (func_800909FC(arg1, D_800E55C0_monkeys[i].unk24, D_800E55C0_monkeys[i].unk28, D_800E55C0_monkeys[i].unk2C) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
