#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Was Trampoline_Init. In game (room 0x07, in-game check 2026-10-09) the object is a red shelf-shaped mushroom
// on a tree trunk; landing on it throws Spike up (y -512 -> -1567) and he bounces again on the next landing.
s32 Bouncer_Init_800939FC(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    e->state = 0;
    e->unk6 = 0;
    // unkC > 0: the trampoline plays the model's animation (state 3 in Bouncer_Update) instead of squashing the model
    if (e->unkC > 0) {
        *D_800B4E24_roomModels[obj->model].model |= 0x2000;
    }
    return 0;
}
