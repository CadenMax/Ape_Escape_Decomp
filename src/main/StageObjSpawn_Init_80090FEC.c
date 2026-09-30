#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void StageObj_Place_8009B658(s32, s32, s32, SpawnEntry *);

s32 StageObjSpawn_Init_80090FEC(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->areaMask = 0x1111;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->unk6 = 0;
    StageObj_Place_8009B658(e->unk8, e->roomObj, e->unkA, e);
    return 0;
}
