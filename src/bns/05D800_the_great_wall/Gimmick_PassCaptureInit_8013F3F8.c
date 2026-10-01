#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg0Struct;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Camera_DisableAllZones_8004BD2C(void);

s32 Gimmick_PassCaptureInit_8013F3F8(Arg0Struct *self) {
    s32 sub;
    s32 flag;
    SpawnEntry *entry;
    s32 idx;
    RoomObj *obj;

    sub = self->unk8;
    flag = 0;
    self->unk2 = 0;
    self->unk6 = 0;
    if (sub >= 0) {
        entry = &D_800EC410_game.spawnEntries[sub];
        flag = entry->unk6;
    }
    if (flag != 0) {
        idx = self->unkC;
        if (idx >= 0) {
            entry = &D_800EC410_game.spawnEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->unkE;
        if (idx >= 0) {
            entry = &D_800EC410_game.spawnEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        Camera_DisableAllZones_8004BD2C();
        self->unk2 = 3;
    }
    return 0;
}
