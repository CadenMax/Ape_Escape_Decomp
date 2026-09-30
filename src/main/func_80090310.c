#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20[6];
} Item;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Node;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80090310(Node *arg0);

s32 func_80090310(Node *arg0) {
    Item *item;
    s16 idx;

    idx = arg0->unk4;
    if (idx < 0) {
        return 0;
    }

    item = &D_800EC410.roomObjs[idx];
    arg0->unk2 = 1;
    if (item->unkE >= 0) {
        D_800B4E24[item->unkE].areaMask = 0xFFFF;
    }
    item->unk18 = (item->unk18 & 0xFFF0) | 2;
    if (arg0->unkE >= 0) {
        func_80090310(&D_800EC410.spawnEntries[arg0->unkE]);
    }
    if (arg0->unk10 >= 0) {
        func_80090310(&D_800EC410.spawnEntries[arg0->unk10]);
    }
    if (arg0->unk12 >= 0) {
        func_80090310(&D_800EC410.spawnEntries[arg0->unk12]);
    }
    arg0->unkE = item->unk0;
    arg0->unk10 = item->unk2;
    arg0->unk12 = item->unk4;
    return 0;
}
