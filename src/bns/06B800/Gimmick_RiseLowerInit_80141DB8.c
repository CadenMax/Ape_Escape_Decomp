#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseLowerInit_80141DB8(Arg *arg0) {
    RoomObj *thing;
    s16 idx;

    thing = D_800EC410_game.roomObjs + arg0->unk4;
    thing->baseX = thing->x;
    thing->baseY = thing->y;
    thing->baseZ = thing->z;
    arg0->unk2 = 4;
    arg0->unk6 = 0;
    arg0->unkA = 0;
    idx = thing->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }
    return 0;
}
