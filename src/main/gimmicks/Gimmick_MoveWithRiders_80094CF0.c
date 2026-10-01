#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "rccar.h"

extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;

extern s32 RoomObj_ContainsPoint_800909FC(RoomObj *, s32, s32, s32);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);

s32 Gimmick_MoveWithRiders_80094CF0(s32 idx, s16 arg1, s16 arg2, s16 arg3) {
    SpawnEntry *e;
    RoomObj *obj;
    s16 dx;
    s16 dy;
    s16 dz;

    dx = arg1;
    dy = arg2;
    dz = arg3;

    if (idx < 0) {
        return 0;
    }

    e = &D_800EC410_game.spawnEntries[idx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (RoomObj_ContainsPoint_800909FC(obj, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        D_800EC2A0_player.posX += arg1;
        D_800EC2A0_player.posY += arg2;
        D_800EC2A0_player.posZ += arg3;
        Camera_MoveCurrent_800476B0(arg1, arg2, arg3);
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (RoomObj_ContainsPoint_800909FC(obj, D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ) != 0) {
            D_800F5AE0_rcCar.posX += arg1;
            D_800F5AE0_rcCar.posY += arg2;
            D_800F5AE0_rcCar.posZ += arg3;
        }
    }

    obj->x += dx;
    obj->y += dy;
    obj->z += dz;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += dx;
        D_800B4E24_roomModels[obj->model].posY += dy;
        D_800B4E24_roomModels[obj->model].posZ += dz;
    }

    // type 0xB: unkA is the next entry of the chain, moved along
    if (e->type == 0xB && e->unkA >= 0) {
        Gimmick_MoveWithRiders_80094CF0(e->unkA, dx, dy, dz);
    }

    return 0;
}
