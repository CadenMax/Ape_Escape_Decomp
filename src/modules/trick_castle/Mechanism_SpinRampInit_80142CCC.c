#include "ctx.h"

typedef struct {
    s16 unk0, state, index, counter, channel, kind, value;
} Task;

typedef struct {
    u8 pad0[0xC];
    s16 scale;
    u8 padE[4];
    u16 flags12;
    u8 pad14[4];
    u16 flags18;
    u8 pad1A[2];
    s16 state;
    u8 pad1E[14];
    s16 unk2C, unk2E;
    u8 pad30[6];
    s16 unk36;
} Entry;

typedef struct {
    s16 unk0, state;
    u8 pad4[20];
} Channel;

typedef struct {
    u8 pad0[0x214];
    Entry *entries;
    u8 pad218[0x10];
    Channel *channels;
} Extra;

extern struct {
    u8 pad0[0x8000];
    Extra extra;
} D_800EC410_game;

s32 Mechanism_SpinRampInit_80142CCC(Task *task) {
    u32 base = (u32)&D_800EC410_game;
    Extra *extra = (Extra *)(base + 0x8000);
    Entry *entry = &extra->entries[task->index];
    Channel *channel = extra->channels + task->channel;

    if (channel->state == 3) {
        task->state = 2;

        if (task->kind == 1) {
            entry->unk2E = task->value;
        } else if (task->kind == 2) {
            s32 scale = entry->scale;
            scale *= 2;
            entry->unk2C = task->value;
            entry->state = 2;
            entry->unk36 = 0;
            entry->flags12 |= 0x103;
            entry->flags18 = (entry->flags18 & ~15) | 2;
            entry->scale = scale / 360;
        }
    } else {
        task->state = 0;
        task->counter = 0;
    }

    return 0;
}
