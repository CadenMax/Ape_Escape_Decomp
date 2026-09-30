#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct WorkArg {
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
    u16 unk14;
} WorkArg;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

s32 Gimmick_DriftPlatformInit_80140E1C(WorkArg *self) {
    RoomObj *ent;
    SpawnEntry *node;
    s32 t;
    s32 v;

    ent = &D_800EC410_game.roomObjs[self->unk4];
    ent->baseX = ent->x;
    ent->baseY = ent->y;
    ent->baseZ = ent->z;
    self->unk2 = 0;
    self->unk6 = 0;
    if (self->unk8 >= 0) {
        node = D_800EC410_game.spawnEntries + self->unk8;
        ent = &D_800EC410_game.roomObjs[node->roomObj];
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        self->unk10 = ent->baseX;
        self->unk12 = ent->baseY;
        t = ((s32) (D_800AE9D0_rand1 >> 8) * 0x740) / 256;
        v = t - 0x3A0;
        self->unk14 = v;
        if (v < 0) {
            self->unk14 = t - 0x520;
        } else {
            self->unk14 = t - 0x220;
        }
        self->unk14 += 0x80;
    }
    return 0;
}
