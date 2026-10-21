#include "ctx.h"
#include "monkey.h"

typedef struct {
    s16 x;                              // RoomObj.x
    s16 y;                              // RoomObj.y
    s16 z;                              // RoomObj.z
    s16 sizeX;                          // RoomObj.sizeX
    s16 sizeY;                          // RoomObj.sizeY
    s16 sizeZ;                          // RoomObj.sizeZ
} Box;

extern Monkey D_800E55C0_monkeys[8];

s32 Mechanism_MonkeyOnBox_80094F3C(Box *box) {
    s32 i;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].posZ - box->z) < box->sizeZ) {
                if (abs(D_800E55C0_monkeys[i].posX - box->x) < box->sizeX) {
                    y = D_800E55C0_monkeys[i].posY;
                    if (y >= box->y - box->sizeY - 0x10 && y < box->y) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
