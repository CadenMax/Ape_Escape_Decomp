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

s32 Gimmick_ModelOnTriggerUpdate_801438E8(Cmd *arg0, s32 arg1, RoomObj *arg2) {
    s32 temp;
    SpawnEntry *p;

    if (arg0->unk4 >= 0) {
        arg2 = &D_800EC410_game.roomObjs[arg0->unk4];
    }
    if (arg0->unk2 == 0) {
        p = &D_800EC410_game.spawnEntries[arg0->unk8];
        if ((p->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
            temp = arg0->unkA;
            arg0->unk2 = 1;
            if (temp == 0) {
                D_800B4E24_roomModels[arg0->unkC].areaMask = 0;
                if (arg0->unk4 >= 0) {
                    arg2->flags |= 0x8000;
                }
            } else if (temp == 2) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[arg0->unkC], arg0->unkE);
            } else {
                D_800B4E24_roomModels[arg0->unkC].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
