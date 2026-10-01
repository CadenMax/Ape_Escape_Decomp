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
} Actor;

extern Game D_800EC410_game;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_EnableOnCrossXInit_80142D9C(Actor *self) {
    SpawnEntry *e;
    RoomObj *obj;

    e = &D_800EC410_game.spawnEntries[self->unk8];
    if ((e->state == 1) || (Save_ProgressByte_8009648C(0xD) == 5)) {
        self->unk2 = 2;
        e = &D_800EC410_game.spawnEntries[self->unkC];
        e->state = 0;
    } else {
        self->unk2 = 0;
        e = &D_800EC410_game.spawnEntries[self->unkC];
        e->state = 3;
    }
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    self->unk6 = -1;
    return 0;
}
