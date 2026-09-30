#include "ctx.h"
#include "monkey.h"

typedef struct Actor {
    u8 pad0[0x24];
    VECTOR unk24;
    u8 pad34[0x70 - 0x34];
    s32 unk70;
    u8 pad74[0x7A - 0x74];
    u8 unk7A;
    u8 pad7B[0x250 - 0x7B];
} Actor;

extern VECTOR D_800EC2C4;
extern Actor D_800F5AE0_rcCar;
extern Monkey D_800E55C0_monkeys[];

extern s32 func_8008ED50(VECTOR *, void *, s16, s16 *);

s32 func_8008EC38(void *arg0, s16 arg1, s16 *arg2) {
    s32 i;

    if (func_8008ED50(&D_800EC2C4, arg0, arg1, arg2) != 0) {
        return 1;
    }
    if (D_800F5AE0_rcCar.unk70 != 0) {
        if (func_8008ED50(&D_800F5AE0_rcCar.unk24, arg0, arg1, arg2) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (func_8008ED50((VECTOR *)&D_800E55C0_monkeys[i].posX, arg0, arg1, arg2) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
