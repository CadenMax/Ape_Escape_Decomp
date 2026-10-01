#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u16 unk14;
} Arg;

extern Game D_800EC410_game;
extern s16 D_80141B3C_countLiftSe;

s32 Gimmick_CountLiftInit_80140048(Arg *self) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    obj->phase = 0;
    self->unk2 = 0;
    self->unk6 = 0;
    self->unk12 = 0;
    D_80141B3C_countLiftSe = -1;
    self->unk14 = obj->y;
    idx = self->unk8;
    if (idx >= 0) {
        e = &D_800EC410_game.spawnEntries[idx];
        e->unk6 = self->unkA;
    }
    return 0;
}
