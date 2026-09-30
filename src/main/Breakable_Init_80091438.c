#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 Breakable_Init_80091438(SpawnEntry *arg0) {
    RoomObj *entry;
    s32 idx;

    entry = &D_800EC410.roomObjs[arg0->roomObj];
    if (arg0->unkA == 0) {
        arg0->state = 0;
        arg0->unk6 = 3;
        arg0->unkA = 0;
        arg0->count = 0;
    } else {
        arg0->state = 1;
        idx = entry->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        entry->flags = entry->flags | 0x8000;
    }
    return 0;
}
