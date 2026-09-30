#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg0;

extern Game D_800EC410_game;
extern s16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s16, RoomObj *);

s32 Gimmick_ModelOnTriggerInit_801437B4(Arg0 *arg0, s32 arg1, RoomObj *arg2) {
    s32 temp_a0;
    s32 temp_v1;
    RoomObj *var_a2;
    SpawnEntry *sp;

    var_a2 = arg2;
    temp_a0 = arg0->unk4;
    if (temp_a0 >= 0) {
        var_a2 = D_800EC410_game.roomObjs + temp_a0;
    }
    sp = D_800EC410_game.spawnEntries + arg0->unk8;
    if ((sp->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
        temp_v1 = arg0->unkA;
        arg0->unk2 = 1;
        if (temp_v1 == 0) {
            D_800B4E24_roomModels[arg0->unkC].areaMask = 0;
            if (arg0->unk4 >= 0) {
                var_a2->flags |= 0x8000;
            }
        } else if (temp_v1 == 2) {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[arg0->unkC], arg0->unkE, var_a2);
        }
    } else {
        arg0->unk2 = 0;
        if (arg0->unkA == 1) {
            D_800B4E24_roomModels[arg0->unkC].areaMask = 0;
        }
    }
    return 0;
}
