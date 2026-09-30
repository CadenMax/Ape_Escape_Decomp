#include "ctx.h"
#include "monkey.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Box;

extern Monkey D_800E55C0_monkeys[8];

s32 Gimmick_MonkeyOnBox_80094F3C(Box *arg0) {
    s32 i;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].posZ - arg0->unk4) < arg0->unkA) {
                if (abs(D_800E55C0_monkeys[i].posX - arg0->unk0) < arg0->unk6) {
                    y = D_800E55C0_monkeys[i].posY;
                    if (y >= arg0->unk2 - arg0->unk8 - 0x10 && y < arg0->unk2) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
