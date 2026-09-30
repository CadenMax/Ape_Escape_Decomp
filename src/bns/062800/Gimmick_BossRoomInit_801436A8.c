#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg801436A8 {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
} Arg801436A8;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_BossRoomInit_801436A8(Arg801436A8 *arg0) {
    SpawnEntry *ent;
    RoomObj *obj;
    s32 idx;
    s32 idx2;
    s32 st;
    u16 raw;

    if (D_800EC410_game.gameMode == 0x13) {
        ent = &D_800EC410_game.spawnEntries[arg0->unkC];
        if (ent->state == 4) {
            ent->state = 5;
        }
        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        idx = obj->model;
        obj->flags |= 0x8000;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        arg0->unk2 = 5;
        return 0;
    }
    raw = arg0->unk8;
    arg0->unk6 = 0;
    arg0->unk2 = raw;
    st = (s16) raw;
    if (st == 5) {
        ent = &D_800EC410_game.spawnEntries[arg0->unkC];
        if (ent->state == 4) {
            ent->state = st;
        }
        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        idx2 = obj->model;
        obj->flags |= 0x8000;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
    }
    return 0;
}
