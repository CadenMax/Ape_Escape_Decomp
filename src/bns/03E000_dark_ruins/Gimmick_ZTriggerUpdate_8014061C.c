#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern s32 D_800EC2CC_playerPosZ;
extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_ZTriggerUpdate_8014061C(SpawnEntry *g) {
    SpawnEntry *target;
    RoomObj *obj;
    s32 targetIdx;
    s32 modelIdx;

    if (g->state == 0 && g->unk8 < D_800EC2CC_playerPosZ) {
        targetIdx = g->unkA;
        g->state = 1;
        if (targetIdx >= 0) {
            target = &D_800EC410_game.gimmickEntries[targetIdx];
            obj = &D_800EC410_game.roomObjs[target->roomObj];
            if (target->state == 1) {
                target->state = 2;
                modelIdx = obj->model;
                if (modelIdx >= 0) {
                    D_800B4E24_roomModels[modelIdx].areaMask = 0xFFFF;
                }
            }
        }
    }
    return 0;
}
