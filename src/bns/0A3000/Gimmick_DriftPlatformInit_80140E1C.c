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

s32 Gimmick_DriftPlatformInit_80140E1C(WorkArg *arg0) {
    RoomObj *ent;
    SpawnEntry *node;
    s32 t;
    s32 v;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    ent->baseX = ent->x;
    ent->baseY = ent->y;
    ent->baseZ = ent->z;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (arg0->unk8 >= 0) {
        node = D_800EC410_game.spawnEntries + arg0->unk8;
        ent = &D_800EC410_game.roomObjs[node->roomObj];
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        arg0->unk10 = ent->baseX;
        arg0->unk12 = ent->baseY;
        t = ((s32) (D_800AE9D0_rand1 >> 8) * 0x740) / 256;
        v = t - 0x3A0;
        arg0->unk14 = v;
        if (v < 0) {
            arg0->unk14 = t - 0x520;
        } else {
            arg0->unk14 = t - 0x220;
        }
        arg0->unk14 += 0x80;
    }
    return 0;
}
