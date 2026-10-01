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

s32 Gimmick_GrowInInit_80144438(Task *self) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 model;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    trigger = &D_800EC410_game.spawnEntries[self->unk8];
    if (trigger->state == 1) {
        self->unk2 = 2;
    } else {
        model = obj->model;
        obj->flags |= 0x8000;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
        self->unk2 = 0;
        self->unk6 = 0;
        obj->unk32 = obj->sizeX;
        obj->unk34 = obj->sizeY;
        obj->unk36 = obj->sizeZ;
    }
    return 0;
}
