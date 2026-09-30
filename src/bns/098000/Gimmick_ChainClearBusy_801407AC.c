#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_ChainClearBusy_801407AC(s16 arg0, s16 arg1) {
    RoomObj *a;

    if (arg1 >= 0) {
        a = &D_800EC410_game.roomObjs[arg1];
        a->flags &= 0x7FFF;
    }
    if (arg0 < 0) {
        return 0;
    }
    Gimmick_ChainClearBusy_801407AC(D_800EC410_game.spawnEntries[arg0].unk8,
                  D_800EC410_game.spawnEntries[arg0].unkA);
    return 0;
}
