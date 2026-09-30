#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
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
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnTriggerInit_80141A6C(Ctrl *self) {
    s32 mdl;
    s32 st;
    s32 idx;
    RoomObj *obj;
    SpawnEntry *trig;

    obj = D_800EC410_game.roomObjs + self->unk4;
    mdl = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    if (mdl >= 0) {
        D_800B4E24_roomModels[mdl].areaMask = 0;
    }
    idx = self->unkA;
    self->unk6 = 0;
    if (idx >= 0) {
        trig = D_800EC410_game.spawnEntries + idx;
        st = trig->state;
        if (st == 1) {
            mdl = obj->model;
            if (mdl >= 0) {
                D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->unk2 = st;
            return 0;
        }
    }
    self->unk2 = 0;
    self->unk16 = -1;
    return 0;
}
