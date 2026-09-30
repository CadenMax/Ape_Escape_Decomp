#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// // Gimmick init paired with func_8009184C (bns 042800, 05D800): room object mode 1 (links only), model hidden (areaMask 0), state 0; Gimmick_Trigger_8008FD10 later shows it and sets mode 2.
s32 Gimmick_MoveStepsInit_800917E4(SpawnEntry *arg0) {
    RoomObj *entry;
    s32 idx;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    idx = entry->model;
    entry->flags = (entry->flags & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }
    arg0->state = 0;
    arg0->unk6 = 0;
    return 0;
}
