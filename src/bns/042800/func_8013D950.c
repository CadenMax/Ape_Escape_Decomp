#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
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
} Bar;

typedef struct Foo {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Foo;

extern Game D_800EC410;

s32 func_8013D950(Foo *arg0) {
    s32 temp;
    Bar *p;

    arg0->unk6 = 0;
    p = D_800EC410.spawnEntries + arg0->unk8;
    temp = p->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
