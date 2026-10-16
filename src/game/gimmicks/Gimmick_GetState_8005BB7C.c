#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s16 Gimmick_GetState_8005BB7C(s32 idx) {
    if (idx < 0) {
        return -1;
    }
    return D_800EC410_game.gimmickEntries[idx].state;
}
