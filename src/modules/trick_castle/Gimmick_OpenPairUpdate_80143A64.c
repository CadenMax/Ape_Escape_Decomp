#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry;

typedef struct Arg {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 1 opens both entries, then 2
    s16 unk4;
    s16 unk6;
    s16 index1;                         // first spawn entry opened (state 4 -> 5)
    s16 index2;                         // second spawn entry opened (state 4 -> 5)
} Arg;

typedef struct Bank {
    u8 pad0[0x100];
    s32 freezeFlags;                    // 0x8100 Game.freezeFlags
    u8 pad104[0x124];
    Entry *gimmickEntries;                // 0x8228 Game.gimmickEntries
} Bank;

extern u8 D_800EC410_game[];
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_OpenPairUpdate_80143A64(Arg *self) {
    u8 *base = D_800EC410_game;
    u32 off = 0x8000;
    Bank *g = (Bank *)(base + off);
    Entry *e;

    if (self->state == 1) {
        self->state = 2;
        e = &g->gimmickEntries[self->index1];
        if (e->state == 4) {
            e->state = 5;
        }
        e = &g->gimmickEntries[self->index2];
        if (e->state == 4) {
            e->state = 5;
        }
        EventCam_Start_8004D3BC(0);
        g->freezeFlags = 7;
    }
    return 0;
}
