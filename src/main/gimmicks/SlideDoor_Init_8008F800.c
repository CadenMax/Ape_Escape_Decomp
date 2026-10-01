#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 SlideDoor_Move_8008FBB0(RoomObj *, s16, s16);

s32 SlideDoor_Init_8008F800(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    switch (e->unk8) {
    case 0:
    case 5:
        obj->baseX -= obj->sizeX;
        e->unkE = obj->sizeX * 2;
        e->unk10 = obj->sizeZ + 0x400;
        e->unk12 = obj->sizeX * 2;
        break;
    case 1:
    case 4:
        obj->baseX += obj->sizeX;
        e->unkE = obj->sizeX * 2;
        e->unk10 = obj->sizeZ + 0x400;
        e->unk12 = obj->sizeX * 2;
        break;
    case 2:
    case 7:
        obj->baseZ += obj->sizeZ;
        e->unkE = obj->sizeX + 0x400;
        e->unk10 = obj->sizeZ * 2;
        e->unk12 = obj->sizeZ * 2;
        break;
    case 3:
    case 6:
        obj->baseZ -= obj->sizeZ;
        e->unkE = obj->sizeX + 0x400;
        e->unk10 = obj->sizeZ * 2;
        e->unk12 = obj->sizeZ * 2;
        break;
    }
    if (e->type == 1) {
        e->state = 3;
        e->unk6 = 0;
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        e->state = 1;
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }
        e->unk6 = e->unk12;
        SlideDoor_Move_8008FBB0(obj, e->unk8, e->unk12);
    }
    return 0;
}
