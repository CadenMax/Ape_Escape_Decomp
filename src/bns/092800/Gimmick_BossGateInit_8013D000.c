#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 Gimmick_BossGateInit_8013D000(SpawnEntry *arg0) {
    RoomObj *temp;
    s16 idx;

    arg0->unk6 = 0;
    arg0->state = arg0->unk8;
    temp = &D_800EC410.roomObjs[arg0->roomObj];
    temp->flags |= 0x8000;
    idx = arg0->unkC;
    if (idx >= 0) {
        D_800B4E24[idx].areaMask = 0;
    }
    return 0;
}
