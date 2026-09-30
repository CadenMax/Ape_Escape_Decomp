#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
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
    s16 unk16;
} Actor;

extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_SpinEaseInit_8013E2A8(Actor *g) {
    SpawnEntry *e = &D_800EC410_game.spawnEntries[g->unk8];
    RoomObj *obj;

    if (e->state != 0) {
        g->unk2 = 2;
        obj = &D_800EC410_game.roomObjs[g->unk4];
        obj->unk2A = g->unkA;
        obj = &D_800EC410_game.roomObjs[g->unk4 + 1];
        obj->unk2A = g->unkA;
    } else {
        g->unk2 = 0;
        obj = &D_800EC410_game.roomObjs[g->unk4];
        g->unk14 = obj->unk2A;
        g->unk16 = D_800EC410_game.roomObjs[g->unk4 + 1].unk2A;
        g->unk12 = Sound_PlayLooped_800879B8(0, 0xB4);
    }
    g->unk6 = 0;
    return 0;
}
