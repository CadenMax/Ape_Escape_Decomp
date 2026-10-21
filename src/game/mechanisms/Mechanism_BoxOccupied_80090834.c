#include "ctx.h"
#include "player.h"
#include "monkey.h"
#include "game.h"
#include "roomobj.h"
#include "rccar.h"

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;
extern Monkey D_800E55C0_monkeys[8];

extern s32 RoomObj_ContainsPoint_800909FC(RoomObj *, s32, s32, s32);

s32 Mechanism_BoxOccupied_80090834(s32 checkMonkeys, RoomObj *obj) {
    RoomObj *list;
    RoomObj *box;
    s32 i;
    s32 dx;
    s32 dz;

    if (RoomObj_ContainsPoint_800909FC(obj, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        return 1;
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (RoomObj_ContainsPoint_800909FC(obj, D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ) != 0) {
            return 1;
        }
    }

    i = D_800EC410_game.roomObjCount - 1;
    if (i >= 0) {
        list = D_800EC410_game.roomObjs;
        do {
            box = &list[i];
            if (((u8)box->kind) == 1) {
                dx = box->x - obj->x;
                if ((dx < 0 ? -dx : dx) < box->sizeX + obj->sizeX) {
                    dz = box->z - obj->z;
                    if ((dz < 0 ? -dz : dz) < box->sizeZ + obj->sizeZ) {
                        if (box->y >= obj->y - obj->sizeY && obj->y >= box->y) {
                            return 1;
                        }
                    }
                }
            }
        } while (--i >= 0);
    }

    if (checkMonkeys == 0) {
        return 0;
    }

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (RoomObj_ContainsPoint_800909FC(obj, D_800E55C0_monkeys[i].posX, D_800E55C0_monkeys[i].posY, D_800E55C0_monkeys[i].posZ) != 0) {
                return 1;
            }
        }
    }

    return 0;
}
