#include "ctx.h"
#include "monkey.h"

extern Monkey D_800E55C0_monkeys[8];
extern int abs(int);

s32 Mechanism_FallingFloorMonkeyOn_80141034(s16 *box) {
    s32 i;
    s16 top;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].posZ - box[2]) < box[5]) {
                if (abs(D_800E55C0_monkeys[i].posX - box[0]) < box[3]) {
                    top = box[1];
                    y = D_800E55C0_monkeys[i].posY;
                    if (y >= (top - box[4] - 0x10)) {
                        if (y < top) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}
