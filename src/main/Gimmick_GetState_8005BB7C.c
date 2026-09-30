#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s16 Gimmick_GetState_8005BB7C(s32 arg0) {
    if (arg0 < 0) {
        return -1;
    }
    return D_800EC410_game.spawnEntries[arg0].state;
}
