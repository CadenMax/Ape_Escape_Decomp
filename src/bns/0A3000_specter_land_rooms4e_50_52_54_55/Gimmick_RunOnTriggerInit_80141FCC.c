#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

extern Game D_800EC410_game;

s32 Gimmick_RunOnTriggerInit_80141FCC(Arg0 *self) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 state;

    obj = D_800EC410_game.roomObjs + self->unk4;
    e = D_800EC410_game.spawnEntries + self->unk8;
    state = e->state;
    if (state == 1) {
        self->unk2 = state;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        self->unk2 = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }
    self->unk6 = 0;
    return 0;
}
