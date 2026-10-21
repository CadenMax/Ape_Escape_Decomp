#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Breakable_Init_80091438(Mechanism *e) {
    RoomObj *obj;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unkA != 0 at room start: start broken (model hidden, collision off); otherwise it is the hit counter (Breakable_Update's unk8[1]) and unk6 = 3 the first mesh slot
    if (e->unkA == 0) {
        e->state = 0;
        e->unk6 = 3;
        e->unkA = 0;
        e->unk16 = 0;
    } else {
        e->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags = obj->flags | 0x8000;
    }

    return 0;
}
