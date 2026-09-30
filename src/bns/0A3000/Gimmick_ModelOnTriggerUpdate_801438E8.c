#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Cmd {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Cmd;

extern Game D_800EC410_game;
extern s16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s16);

s32 Gimmick_ModelOnTriggerUpdate_801438E8(Cmd *self, s32 arg1, RoomObj *obj) {
    s32 mode;
    SpawnEntry *e;

    if (self->unk4 >= 0) {
        obj = &D_800EC410_game.roomObjs[self->unk4];
    }
    if (self->unk2 == 0) {
        e = &D_800EC410_game.spawnEntries[self->unk8];
        if ((e->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
            mode = self->unkA;
            self->unk2 = 1;
            if (mode == 0) {
                D_800B4E24_roomModels[self->unkC].areaMask = 0;
                if (self->unk4 >= 0) {
                    obj->flags |= 0x8000;
                }
            } else if (mode == 2) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->unkC], self->unkE);
            } else {
                D_800B4E24_roomModels[self->unkC].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
