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

s32 Gimmick_BossRoomInit_801436A8(Arg801436A8 *self) {
    SpawnEntry *ent;
    RoomObj *obj;
    s32 model;
    s32 model2;
    s32 state;
    u16 raw;

    if (D_800EC410_game.gameMode == 0x13) {
        ent = &D_800EC410_game.spawnEntries[self->unkC];
        if (ent->state == 4) {
            ent->state = 5;
        }
        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        model = obj->model;
        obj->flags |= 0x8000;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
        self->unk2 = 5;
        return 0;
    }
    raw = self->unk8;
    self->unk6 = 0;
    self->unk2 = raw;
    state = (s16) raw;
    if (state == 5) {
        ent = &D_800EC410_game.spawnEntries[self->unkC];
        if (ent->state == 4) {
            ent->state = state;
        }
        obj = &D_800EC410_game.roomObjs[ent->roomObj];
        model2 = obj->model;
        obj->flags |= 0x8000;
        if (model2 >= 0) {
            D_800B4E24_roomModels[model2].areaMask = 0;
        }
    }
    return 0;
}
