#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_BreakOnContactInit_8013F9C0(Mechanism *g) {
    RoomObj *e;
    RoomObj *e2;

    e = &D_800EC410_game.roomObjs[g->roomObj];

    if (g->unk8 == 0) {
        g->state = 0;
        g->unk6 = 0;
    } else {
        g->state = 1;

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0;
        }

        e->flags |= 0x8000;

        if (g->unkA >= 0) {
            e2 = &D_800EC410_game.roomObjs[g->unkA];
            e2->flags |= 0x8000;

            if (e2->model >= 0) {
                D_800B4E24_roomModels[e2->model].areaMask = 0;
            }
        }
    }

    return 0;
}
