#include "ctx.h"
#include "player.h"
#include "monkey.h"
#include "game.h"
#include "roomobj.h"

typedef struct RcCar {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x70 - 0x30];
    s32 unk70;
} RcCar;

extern Player D_800EC2A0_player;
extern RcCar D_800F5AE0_rcCar;
extern Game D_800EC410;
extern Monkey D_800E55C0_monkeys[8];

extern s32 func_800909FC(RoomObj *, s32, s32, s32);

s32 func_80090834(s32 arg0, RoomObj *arg1) {
    RoomObj *list;
    RoomObj *box;
    s32 i;
    s32 dx;
    s32 dz;

    if (func_800909FC(arg1, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        return 1;
    }
    if (D_800F5AE0_rcCar.unk70 != 0) {
        if (func_800909FC(arg1, D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C) != 0) {
            return 1;
        }
    }

    i = D_800EC410.roomObjCount - 1;
    if (i >= 0) {
        list = D_800EC410.roomObjs;
        do {
            box = &list[i];
            if (((u8)box->kind) == 1) {
                dx = box->x - arg1->x;
                if ((dx < 0 ? -dx : dx) < box->sizeX + arg1->sizeX) {
                    dz = box->z - arg1->z;
                    if ((dz < 0 ? -dz : dz) < box->sizeZ + arg1->sizeZ) {
                        if (box->y >= arg1->y - arg1->sizeY && arg1->y >= box->y) {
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
        if (D_800E55C0_monkeys[i].state == 4) {
            if (func_800909FC(arg1, D_800E55C0_monkeys[i].posX, D_800E55C0_monkeys[i].posY, D_800E55C0_monkeys[i].posZ) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
