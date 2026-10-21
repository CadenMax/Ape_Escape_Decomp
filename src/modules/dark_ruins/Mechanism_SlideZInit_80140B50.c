#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_SlideZInit_80140B50(Mechanism *g) {
    RoomObj *obj;
    s16 offset;
    u16 newZ;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseZ = obj->z;

    if (g->unk14 == 0) {
        g->state = 0;
        g->unk6 = 0;
    } else {
        g->state = 2;
        offset = obj->sizeZ * 2;
        g->unk6 = offset;
        newZ = obj->baseZ + offset;
        obj->z = newZ;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posZ = newZ;
        }
    }

    return 0;
}
