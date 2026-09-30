#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad2[0x70 - 0x30];
    s32 unk70;
} StructF5AE0;

extern RoomModel *D_800B4E24;
extern Player D_800EC2A0_player;
extern StructF5AE0 D_800F5AE0_rcCar;
extern Game D_800EC410;

extern s32 func_800909FC(RoomObj *, s32, s32, s32);
extern void func_800476B0(s16, s16, s16);

s32 func_80094CF0(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    SpawnEntry *e;
    RoomObj *p;
    s16 dx;
    s16 dy;
    s16 dz;

    dx = arg1;
    dy = arg2;
    dz = arg3;

    if (arg0 < 0) {
        return 0;
    }

    e = &D_800EC410.spawnEntries[arg0];
    p = &D_800EC410.roomObjs[e->roomObj];

    if (func_800909FC(p, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        D_800EC2A0_player.posX += arg1;
        D_800EC2A0_player.posY += arg2;
        D_800EC2A0_player.posZ += arg3;
        func_800476B0(arg1, arg2, arg3);
    }

    if (D_800F5AE0_rcCar.unk70 != 0) {
        if (func_800909FC(p, D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C) != 0) {
            D_800F5AE0_rcCar.unk24 += arg1;
            D_800F5AE0_rcCar.unk28 += arg2;
            D_800F5AE0_rcCar.unk2C += arg3;
        }
    }

    p->x += dx;
    p->y += dy;
    p->z += dz;

    if (p->model >= 0) {
        D_800B4E24[p->model].posX += dx;
        D_800B4E24[p->model].posY += dy;
        D_800B4E24[p->model].posZ += dz;
    }

    if (e->type == 0xB && e->unkA >= 0) {
        func_80094CF0(e->unkA, dx, dy, dz);
    }

    return 0;
}
