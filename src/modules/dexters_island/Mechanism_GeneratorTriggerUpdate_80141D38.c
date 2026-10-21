#include "ctx.h"

typedef struct {
    s16 type, state;                    // 0x00 Mechanism.type
    u8 pad4[4];
    s16 index;
} Object;

typedef struct {
    s16 type, state;                    // 0x00 Mechanism.type
    u8 pad4[20];
} Entry;

typedef struct {
    u8 pad0[0x228];
    Entry *entries;
} Context;

extern u8 D_800EC410_game[];
extern void Zako_TriggerGenerator_80052D0C(s8);

s32 Mechanism_GeneratorTriggerUpdate_80141D38(Object *obj) {
    u32 base = (u32)D_800EC410_game;
    Context *ctx;

    ctx = (Context *)(base + 0x8000);

    if (obj->state == 0) {
        Entry *entry = ctx->entries + obj->index;
        s32 state = entry->state;
        if (state == 1) {
            Zako_TriggerGenerator_80052D0C(1);
            obj->state = state;
        }
    }

    return 0;
}
