#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 SlideDoor_Move_8008FBB0(RoomObj *, s16, s16);

s32 SlideDoor_Init_8008F800(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->baseX = e->x;
    e->baseY = e->y;
    e->baseZ = e->z;
    switch (arg0->unk8) {
    case 0:
    case 5:
        e->baseX -= e->sizeX;
        arg0->unkE = e->sizeX * 2;
        arg0->unk10 = e->sizeZ + 0x400;
        arg0->unk12 = e->sizeX * 2;
        break;
    case 1:
    case 4:
        e->baseX += e->sizeX;
        arg0->unkE = e->sizeX * 2;
        arg0->unk10 = e->sizeZ + 0x400;
        arg0->unk12 = e->sizeX * 2;
        break;
    case 2:
    case 7:
        e->baseZ += e->sizeZ;
        arg0->unkE = e->sizeX + 0x400;
        arg0->unk10 = e->sizeZ * 2;
        arg0->unk12 = e->sizeZ * 2;
        break;
    case 3:
    case 6:
        e->baseZ -= e->sizeZ;
        arg0->unkE = e->sizeX + 0x400;
        arg0->unk10 = e->sizeZ * 2;
        arg0->unk12 = e->sizeZ * 2;
        break;
    }
    if (arg0->type == 1) {
        arg0->state = 3;
        arg0->unk6 = 0;
    } else if (arg0->unkC == 0) {
        arg0->state = 4;
        arg0->unk6 = 0;
    } else {
        arg0->state = 1;
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0;
        }
        arg0->unk6 = arg0->unk12;
        SlideDoor_Move_8008FBB0(e, arg0->unk8, arg0->unk12);
    }
    return 0;
}
