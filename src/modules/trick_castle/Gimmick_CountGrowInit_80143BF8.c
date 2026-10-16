#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void TrickCastle_CountGrowApply_80143E94(RoomObj *, SpawnEntry *);

s32 Gimmick_CountGrowInit_80143BF8(SpawnEntry *e) {
    RoomObj *obj;
    SpawnEntry *target;
    s16 targetIdx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->unk12 = 0;
    e->unk14 = -1;
    e->unk6 = e->unk10;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    targetIdx = e->unkA;
    if (targetIdx >= 0) {
        target = D_800EC410_game.gimmickEntries + targetIdx;
        target->unk6 = 0x1000;
    }
    if (obj->model >= 0) {
        TrickCastle_CountGrowApply_80143E94(obj, e);
    }
    return 0;
}
