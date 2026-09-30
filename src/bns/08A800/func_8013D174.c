#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;

// No caller found in the module or main: returns spawnEntries[1].state >= 4.
s32 func_8013D174(void) {
    return D_800EC410.spawnEntries[1].state >= 4;
}
