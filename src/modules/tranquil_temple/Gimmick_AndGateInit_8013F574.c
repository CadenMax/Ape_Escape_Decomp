#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 fired
    s16 unk4;
    s16 unk6;
    s16 target;                         // spawn entry set to state 5 when it fires
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;                          // nonzero: starts in state 1 with the target already set to 5 (where the value comes from is unverified)
} Entity;

extern Game D_800EC410_game;

// Unreferenced: no handler table in this module or in main points here.
s32 Gimmick_AndGateInit_8013F574(Entity *g) {
    Entity *e = g;
    SpawnEntry *p;

    if (e->unk14 == 0) {
        e->state = 0;
        e->unk14 = 0;
    } else {
        e->state = 1;
        p = &D_800EC410_game.gimmickEntries[e->target];
        p->state = 5;
    }
    e->unk6 = 0;
    return 0;
}
