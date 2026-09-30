#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    s16 unk6;
    u8  pad8[0x20];
    u16 unk28;
    u8  pad2A[0xE];
} UnkA;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    u8  pad4[0x14];
} UnkB;

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

extern Game D_800EC410;

s32 func_80142FD8(UnkArg *arg0) {
    UnkA *temp;
    UnkB *temp2;

    temp = D_800EC410.roomObjs + arg0->unk4;
    temp2 = D_800EC410.spawnEntries + arg0->unk8;
    if (temp2->unk2 == 1) {
        arg0->unk2 = 2;
        temp->unk4 = temp->unk4 + arg0->unkC;
    } else {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        temp->unk28 = temp->unk4;
    }
    return 0;
}
