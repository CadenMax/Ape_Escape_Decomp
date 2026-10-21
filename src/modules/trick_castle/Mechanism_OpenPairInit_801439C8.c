#include "ctx.h"

typedef struct {
    s16 unk0, state, unk4, timer, index1, index2;
    u8 padC[8];
    s16 active;
} Object;

typedef struct {
    s16 unk0, state;
    u8 pad4[20];
} Entry;

typedef struct {
    u8 pad0[0x228];
    Entry *entries;
} Context;

extern u8 D_800EC410_game[];

s32 Mechanism_OpenPairInit_801439C8(Object *obj) {
    u32 base = (u32)D_800EC410_game;
    Entry *entry;
    Context *ctx = (Context *)(base + 0x8000);

    obj->timer = 0;

    if (obj->active == 0) {
        obj->state = 0;
    } else {
        entry = ctx->entries + obj->index1;
        if (entry->state == 4) {
            entry->state = 5;
        }

        entry = ctx->entries + obj->index2;
        if (entry->state == 4) {
            entry->state = 5;
        }

        obj->state = 2;
    }

    return 0;
}
