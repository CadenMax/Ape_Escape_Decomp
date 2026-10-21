#include "ctx.h"
#include "monkey.h"
#include "rccar.h"

extern VECTOR D_800EC2C4_playerPosX;
extern RCCar D_800F5AE0_rcCar;
extern Monkey D_800E55C0_monkeys[];

extern s32 Mechanism_PointInBox_8008ED50(VECTOR *, void *, s16, s16 *);

s32 Mechanism_ActorInBox_8008EC38(void *bounds, s16 unused, s16 *extent) {
    s32 i;

    if (Mechanism_PointInBox_8008ED50(&D_800EC2C4_playerPosX, bounds, unused, extent) != 0) {
        return 1;
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (Mechanism_PointInBox_8008ED50((VECTOR *)&D_800F5AE0_rcCar.posX, bounds, unused, extent) != 0) {
            return 1;
        }
    }

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (Mechanism_PointInBox_8008ED50((VECTOR *)&D_800E55C0_monkeys[i].posX, bounds, unused, extent) != 0) {
                return 1;
            }
        }
    }

    return 0;
}
