#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void GrowBox_Apply_80091BD0(RoomObj *, SpawnEntry *);

s32 GrowBox_Init_80091950(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->unk6 = 0;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    if (obj->model >= 0) {
        GrowBox_Apply_80091BD0(obj, e);
    }
    return 0;
}
