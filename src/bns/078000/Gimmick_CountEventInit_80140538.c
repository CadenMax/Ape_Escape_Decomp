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
} Entity;

typedef struct Actor {
    u8 pad[0x16];
    s16 unk16;
} Actor;

typedef struct ActorList {
    Actor entries[1];
} ActorList;

extern Game D_800EC410_game;

s32 Gimmick_CountEventInit_80140538(Entity *arg0) {
    ActorList *list;

    list = (ActorList *)D_800EC410_game.spawnEntries;
    if (list->entries[arg0->unk8].unk16 > arg0->unkA) {
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
