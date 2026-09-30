#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char pad6[0x12];
    u16 unk18;
    char pad1A[0x1E];
} Struct38;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    char pad6[0xC];
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Entry18;

extern Game D_800EC410;

s32 func_80094A9C(s16 arg0, s16 arg1) {
    Entry18 *entry;
    Struct38 *sp;

    entry = &D_800EC410.spawnEntries[arg0];
    sp = &D_800EC410.roomObjs[entry->unk4];
    sp->unk18 = (sp->unk18 & 0xFFF0) | 2;
    entry->unk2 = arg1;
    entry->unk12 = sp->unk0;
    entry->unk14 = sp->unk2;
    entry->unk16 = sp->unk4;
    return 0;
}
