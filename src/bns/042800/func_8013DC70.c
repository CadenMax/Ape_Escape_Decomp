#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    char padA[0x18 - 0xA];
} UnkA;

typedef struct RoomObj {
    char pad0[0xE];
    s16 unkE;
    char pad10[0x18 - 0x10];
    u16 unk18;
    char pad1A[0x38 - 0x1A];
} UnkB;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8013DC70(s32 arg0, s16 arg1) {
    UnkA *a;
    UnkB *b;
    s16 idx;

    a = &D_800EC410.spawnEntries[arg0];
    b = &D_800EC410.roomObjs[a->unk4];
    b->unk18 = (b->unk18 & 0xFFF0) | 2;
    if (a->unk8 == 0) {
        idx = b->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0xFFFF;
        }
    }
    a->unk2 = arg1;
    return 0;
}
