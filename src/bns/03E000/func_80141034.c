#include "ctx.h"

typedef struct Thing {
    s32 unk00[9];
    s32 x;
    s32 y;
    s32 z;
    u8 unk30[0x4A];
    u8 state;
    u8 unk7B[0x1D5];
} Thing;

extern Thing D_800E55C0_monkeys[8];
extern int abs(int);

s32 func_80141034(s16 *arg0) {
    s32 i;
    s16 a1;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].z - arg0[2]) < arg0[5]) {
                if (abs(D_800E55C0_monkeys[i].x - arg0[0]) < arg0[3]) {
                    a1 = arg0[1];
                    y = D_800E55C0_monkeys[i].y;
                    if (y >= (a1 - arg0[4] - 0x10)) {
                        if (y < a1) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
