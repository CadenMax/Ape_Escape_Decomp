#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

extern Game D_800EC410_game;

s32 Gimmick_SlideZInit_80142FD8(UnkArg *self) {
    RoomObj *obj;
    SpawnEntry *trigger;

    obj = D_800EC410_game.roomObjs + self->unk4;
    trigger = D_800EC410_game.spawnEntries + self->unk8;
    if (trigger->state == 1) {
        self->unk2 = 2;
        obj->z = obj->z + self->unkC;
    } else {
        self->unk2 = 0;
        self->unk6 = 0;
        obj->baseZ = obj->z;
    }
    return 0;
}
