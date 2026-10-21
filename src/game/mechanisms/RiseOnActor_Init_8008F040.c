#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 RiseOnActor_Init_8008F040(Mechanism *e) {
    RoomObj *obj;
    s16 t;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    // unk6 is how far it has risen (0 .. sizeY, 0x20 per frame). Type 1: unkE/unk10 are the x/z half-extents of the area Mechanism_ActorInBox_8008EC38 tests, unkC != 0 starts it in state 0 with unk6 = sizeY. Other types: unkC != 0 starts it risen (state 1, box and model moved up by sizeY: y -= sizeY, y grows down; model hidden)
    if (e->type == 1) {
        t = e->unk8;
        if (t == 0xA || t == 0xC) {
            e->unkE = obj->sizeX * 2;
            e->unk10 = obj->sizeZ + 0x400;
        } else {
            e->unkE = obj->sizeX + 0x400;
            e->unk10 = obj->sizeZ * 2;
        }

        if (e->unkC != 0) {
            e->state = 0;
            e->unk6 = obj->sizeY;
        } else {
            e->state = 3;
            e->unk6 = 0;
        }
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        e->state = 1;
        e->unk6 = obj->sizeY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }

        obj->y -= obj->sizeY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }
    }

    return 0;
}
