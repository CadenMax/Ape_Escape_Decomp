#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_EventCamOnTriggerInit_80143CB8(Obj *self) {
    SpawnEntry *e;
    s32 state;

    e = D_800EC410_game.spawnEntries + self->unk8;
    state = e->state;
    if (state == 1) {
        self->unk2 = state;
    } else {
        self->unk2 = 0;
    }
    return 0;
}
