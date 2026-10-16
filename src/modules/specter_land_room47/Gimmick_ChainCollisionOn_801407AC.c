#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_ChainCollisionOn_801407AC(s16 entryIdx, s16 objIdx) {
    RoomObj *obj;

    if (objIdx >= 0) {
        obj = &D_800EC410_game.roomObjs[objIdx];
        obj->flags &= 0x7FFF;
    }
    if (entryIdx < 0) {
        return 0;
    }
    Gimmick_ChainCollisionOn_801407AC(D_800EC410_game.gimmickEntries[entryIdx].unk8,
                  D_800EC410_game.gimmickEntries[entryIdx].unkA);
    return 0;
}
