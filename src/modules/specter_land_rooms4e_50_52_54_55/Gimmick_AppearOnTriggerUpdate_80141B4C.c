#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Msg {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 watchEntry;                     // spawn entry whose state 1 makes the object appear
    s16 unkC; // 0x0C
    s16 seStep;                         // value of the room object's unk32 (path step counter on path kinds) at which SE 0x9B plays in state 1
} Msg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32);

s32 Gimmick_AppearOnTriggerUpdate_80141B4C(Msg *self) {
    RoomObj *obj;
    SpawnEntry *slot;
    int mode;
    int idx;
    int st;
    int mdl;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    mode = self->state;
    switch (mode) {
    case 0:
        idx = self->watchEntry;
        if (idx >= 0) {
            slot = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + idx * 24);
            st = slot->state;
            if (st == 1) {
                mdl = obj->model;
                if (mdl >= 0) {
                    D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
                }
                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->state = st;
            }
        }
        break;
    case 1:
        if (obj->unk32 == self->seStep) {
            Sound_PlaySEAt_80087AF8(0x9B);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
