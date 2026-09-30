#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
} Actor;

extern Game D_800EC410;

s32 func_8013DBF0(Actor *arg0) {
    Entry *p;
    s32 temp;

    arg0->unk6 = 0;
    if (arg0->unk14 == 0) {
        p = &D_800EC410.spawnEntries[arg0->unk8];
        temp = p->unk2;
        if (temp == 1) {
            arg0->unk2 = temp;
        } else {
            arg0->unk2 = 0;
        }
    } else {
        arg0->unk2 = 2;
    }
    return 0;
}
