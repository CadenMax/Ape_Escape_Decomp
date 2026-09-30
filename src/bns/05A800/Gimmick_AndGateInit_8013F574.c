#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Entity;

extern Game D_800EC410_game;

// // Unreferenced: no handler table in this module or in main points here.
s32 Gimmick_AndGateInit_8013F574(Entity *arg0) {
    Entity *e = arg0;
    SpawnEntry *p;

    if (e->unk14 == 0) {
        e->unk2 = 0;
        e->unk14 = 0;
    } else {
        e->unk2 = 1;
        p = &D_800EC410_game.spawnEntries[e->unk8];
        p->state = 5;
    }
    e->unk6 = 0;
    return 0;
}
