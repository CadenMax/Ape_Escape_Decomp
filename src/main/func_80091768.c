#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Gimmick init paired with the empty update func_800917DC (6 tables): room object mode 1 (links only), state 0; unk8 == 0 hides the model (areaMask 0).
s32 func_80091768(SpawnEntry *arg0) {
    RoomObj *entry;
    s32 idx;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    entry->flags = (entry->flags & 0xFFF0) | 1;
    arg0->state = 0;
    arg0->unk6 = 0;
    if (arg0->unk8 == 0) {
        idx = entry->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
    }
    return 0;
}
