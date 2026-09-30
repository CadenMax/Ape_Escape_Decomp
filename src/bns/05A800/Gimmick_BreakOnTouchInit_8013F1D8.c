#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// // Unreferenced: no handler table in this module or in main points here.
s32 Gimmick_BreakOnTouchInit_8013F1D8(SpawnEntry *arg0) {
    RoomObj *ent;
    s16 idx;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (arg0->unkA == 0) {
        arg0->state = 0;
        arg0->unkA = 0;
    } else {
        arg0->state = 1;
        idx = ent->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        ent->flags |= 0x8000;
    }
    arg0->unk6 = 0;
    return 0;
}
