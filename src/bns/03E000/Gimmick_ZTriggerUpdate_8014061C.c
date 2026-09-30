#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern s32 D_800EC2CC;
extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 Gimmick_ZTriggerUpdate_8014061C(SpawnEntry *arg0) {
    SpawnEntry *slot;
    RoomObj *obj;
    s32 idx;
    s32 idx2;

    if (arg0->state == 0 && arg0->unk8 < D_800EC2CC) {
        idx = arg0->unkA;
        arg0->state = 1;
        if (idx >= 0) {
            slot = &D_800EC410.spawnEntries[idx];
            obj = &D_800EC410.roomObjs[slot->roomObj];
            if (slot->state == 1) {
                slot->state = 2;
                idx2 = obj->model;
                if (idx2 >= 0) {
                    D_800B4E24[idx2].areaMask = 0xFFFF;
                }
            }
        }
    }
    return 0;
}
