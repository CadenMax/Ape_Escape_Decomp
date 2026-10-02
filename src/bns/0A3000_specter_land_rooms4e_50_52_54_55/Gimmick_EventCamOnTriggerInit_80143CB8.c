#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the event camera
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_EventCamOnTriggerInit_80143CB8(Obj *self) {
    SpawnEntry *e;
    s32 state;

    e = D_800EC410_game.gimmickEntries + self->watchEntry;
    state = e->state;
    if (state == 1) {
        self->state = state;
    } else {
        self->state = 0;
    }
    return 0;
}
