#include "ctx.h"
#include "game.h"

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

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 pad[10];
} Slot;

extern Game D_800EC410;

s32 func_8013F574(Entity *arg0) {
    Entity *e = arg0;
    Slot *p;

    if (e->unk14 == 0) {
        e->unk2 = 0;
        e->unk14 = 0;
    } else {
        e->unk2 = 1;
        p = &D_800EC410.spawnEntries[e->unk8];
        p->unk2 = 5;
    }
    e->unk6 = 0;
    return 0;
}
