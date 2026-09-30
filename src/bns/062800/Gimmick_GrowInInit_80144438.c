#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Task {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Task;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_GrowInInit_80144438(Task *arg0) {
    RoomObj *ent;
    SpawnEntry *slot;
    s32 idx;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    slot = &D_800EC410_game.spawnEntries[arg0->unk8];
    if (slot->state == 1) {
        arg0->unk2 = 2;
    } else {
        idx = ent->model;
        ent->flags |= 0x8000;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        ent->unk32 = ent->sizeX;
        ent->unk34 = ent->sizeY;
        ent->unk36 = ent->sizeZ;
    }
    return 0;
}
