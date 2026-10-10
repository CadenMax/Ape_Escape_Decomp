#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// While its own state is 0: collision off (roomObj flags bit 15) while spawn entry unk8 is in state 3 or 4, on otherwise.
s32 Gimmick_CollisionByStateUpdate_801458D4(SpawnEntry *e) {
    SpawnEntry *src = &D_800EC410_game.gimmickEntries[e->unk8];
    RoomObj *obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->state == 0) {
        if (src->state == 3 || src->state == 4) {
            obj->flags |= 0x8000;
        } else {
            obj->flags &= 0x7FFF;
        }
    }
    return 0;
}
