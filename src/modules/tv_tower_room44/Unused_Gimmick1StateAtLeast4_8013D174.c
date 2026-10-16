#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// No caller found in the module or main: returns gimmickEntries[1].state >= 4.
s32 Unused_Gimmick1StateAtLeast4_8013D174(void) {
    return D_800EC410_game.gimmickEntries[1].state >= 4;
}
