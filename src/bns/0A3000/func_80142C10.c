#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    u8 unk0[0x16];
    s16 unk16;
} Entry;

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

extern Game D_800EC410;
extern void func_8008FD10(s32, Actor *);

s32 func_80142C10(Actor *arg0) {
    Entry *base;
    s32 off;

    base = D_800EC410.spawnEntries;
    off = arg0->unk8 * sizeof(Entry);
    if (((Entry *)((u8 *)base + off))->unk16 > arg0->unkA) {
        func_8008FD10(arg0->unkE, arg0);
        func_8008FD10(arg0->unk10, arg0);
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
