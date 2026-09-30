#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    u8 unk4[0x14];
} Entry18;

extern Game D_800EC410;

s16 func_8005BB7C(s32 arg0) {
    if (arg0 < 0) {
        return -1;
    }
    return D_800EC410.spawnEntries[arg0].unk2;
}
