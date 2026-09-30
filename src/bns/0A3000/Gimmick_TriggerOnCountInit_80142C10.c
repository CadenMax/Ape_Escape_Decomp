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

s32 Gimmick_TriggerOnCountInit_80142C10(Actor *self) {
    SpawnEntry *base;
    s32 off;

    base = D_800EC410_game.spawnEntries;
    off = self->unk8 * sizeof(SpawnEntry);
    if (((SpawnEntry *)((u8 *)base + off))->count > self->unkA) {
        Gimmick_Trigger_8008FD10(self->unkE, self);
        Gimmick_Trigger_8008FD10(self->unk10, self);
        self->unk2 = 2;
    } else {
        self->unk2 = 0;
    }
    return 0;
}
