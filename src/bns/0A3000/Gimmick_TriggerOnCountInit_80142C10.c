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
} Actor;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Actor *);

s32 Gimmick_TriggerOnCountInit_80142C10(Actor *arg0) {
    SpawnEntry *base;
    s32 off;

    base = D_800EC410_game.spawnEntries;
    off = arg0->unk8 * sizeof(SpawnEntry);
    if (((SpawnEntry *)((u8 *)base + off))->count > arg0->unkA) {
        Gimmick_Trigger_8008FD10(arg0->unkE, arg0);
        Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
