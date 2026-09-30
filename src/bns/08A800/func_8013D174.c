#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s8 unk00[0x1A];
    s16 unk1A;
} Thing;

extern Game D_800EC410;

s32 func_8013D174(void) {
    return D_800EC410.spawnEntries->unk1A >= 4;
}
