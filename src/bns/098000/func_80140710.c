#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x1E];
} RoomObj;

typedef struct SpawnEntry {
    char pad0[8];
    s16 unk8;
    s16 unkA;
    char padC[0xC];
} SpawnEntry;

extern Game D_800EC410;

s32 func_80140710(s16 arg0, s16 arg1);

s32 func_80140710(s16 arg0, s16 arg1) {
    RoomObj *a;

    if (arg1 >= 0) {
        a = &D_800EC410.roomObjs[arg1];
        a->unk18 |= 0x8000;
    }
    if (arg0 < 0) {
        return 0;
    }
    func_80140710(D_800EC410.spawnEntries[arg0].unk8, D_800EC410.spawnEntries[arg0].unkA);
    return 0;
}
