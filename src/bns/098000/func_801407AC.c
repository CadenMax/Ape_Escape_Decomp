#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} RoomObj;

typedef struct SpawnEntry {
    u8 unk00[8];
    s16 unk08;
    s16 unk0A;
    u8 unk0C[0xC];
} SpawnEntry;

extern Game D_800EC410;

s32 func_801407AC(s16 arg0, s16 arg1) {
    RoomObj *a;

    if (arg1 >= 0) {
        a = &D_800EC410.roomObjs[arg1];
        a->unk18 &= 0x7FFF;
    }
    if (arg0 < 0) {
        return 0;
    }
    func_801407AC(D_800EC410.spawnEntries[arg0].unk08,
                  D_800EC410.spawnEntries[arg0].unk0A);
    return 0;
}
