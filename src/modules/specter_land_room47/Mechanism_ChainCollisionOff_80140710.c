#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_ChainCollisionOff_80140710(s16 arg0, s16 arg1);

s32 Mechanism_ChainCollisionOff_80140710(s16 entryIdx, s16 objIdx) {
    RoomObj *obj;

    if (objIdx >= 0) {
        obj = &D_800EC410_game.roomObjs[objIdx];
        obj->flags |= 0x8000;
    }

    if (entryIdx < 0) {
        return 0;
    }

    Mechanism_ChainCollisionOff_80140710(D_800EC410_game.mechanisms[entryIdx].unk8, D_800EC410_game.mechanisms[entryIdx].unkA);
    return 0;
}
