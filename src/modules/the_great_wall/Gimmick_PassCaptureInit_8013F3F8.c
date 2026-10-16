#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 inside;                         // 1 while Spike is within radius of the pass entry's object
    s16 watchEntry;                     // spawn entry whose unk6 != 0 during a capture (playerMode 8) moves state 1 -> 2; already non-zero at init skips to state 3
    s16 passEntry;                      // spawn entry whose object Spike passes; set to state 2 when passed, 5 at the end
    s16 target;                         // first spawn entry started at the end (state 1, links running, model shown)
    s16 target2;                        // second spawn entry started at the end
    s16 radius;                         // distance from the pass object that counts as near
} Arg0Struct;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Camera_SetAllZonesPersistent_8004BD2C(void);

s32 Gimmick_PassCaptureInit_8013F3F8(Arg0Struct *self) {
    s32 sub;
    s32 flag;
    SpawnEntry *entry;
    s32 idx;
    RoomObj *obj;

    sub = self->watchEntry;
    flag = 0;
    self->state = 0;
    self->inside = 0;
    if (sub >= 0) {
        entry = &D_800EC410_game.gimmickEntries[sub];
        flag = entry->unk6;
    }
    if (flag != 0) {
        idx = self->target;
        if (idx >= 0) {
            entry = &D_800EC410_game.gimmickEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        idx = self->target2;
        if (idx >= 0) {
            entry = &D_800EC410_game.gimmickEntries[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        Camera_SetAllZonesPersistent_8004BD2C();
        self->state = 3;
    }
    return 0;
}
