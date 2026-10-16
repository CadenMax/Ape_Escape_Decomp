#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(RoomModel *arg0, s32 arg1);

// While its own state is 0: hides room model unkC (areaMask 0) while spawn entry unk8 is in state 2 or 4;
// otherwise shows it (areaMask 0xFFFF) with mesh unkE, or unk10 when spawn entry unk12 is in state 2 or 4.
s32 Gimmick_ModelOnStateUpdate_80145778(SpawnEntry *e) {
    SpawnEntry *src = &D_800EC410_game.gimmickEntries[e->unk8];

    if (e->state == 0) {
        if (src->state == 2 || src->state == 4) {
            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0;
            }
        } else {
            if (e->unkC >= 0) {
                D_800B4E24_roomModels[e->unkC].areaMask = 0xFFFF;
            }
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[e->unkC], e->unkE);
            if (e->unk10 >= 0) {
                src = &D_800EC410_game.gimmickEntries[e->unk12];
                if (src->state == 2 || src->state == 4) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[e->unkC], e->unk10);
                }
            }
        }
    }
    return 0;
}
