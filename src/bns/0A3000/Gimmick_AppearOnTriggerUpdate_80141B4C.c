#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Msg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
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

    obj = &D_800EC410_game.roomObjs[self->unk4];
    mode = self->unk2;
    switch (mode) {
    case 0:
        idx = self->unkA;
        if (idx >= 0) {
            slot = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + idx * 24);
            st = slot->state;
            if (st == 1) {
                mdl = obj->model;
                if (mdl >= 0) {
                    D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
                }
                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->unk2 = st;
            }
        }
        break;
    case 1:
        if (obj->unk32 == self->unkE) {
            Sound_PlaySEAt_80087AF8(0x9B);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
