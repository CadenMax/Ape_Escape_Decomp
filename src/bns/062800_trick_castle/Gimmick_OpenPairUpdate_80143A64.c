#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

typedef struct Bank {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0x124];
    Entry *unk228;
} Bank;

extern u8 D_800EC410_game[];
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_OpenPairUpdate_80143A64(Arg *self) {
    u8 *base = D_800EC410_game;
    u32 off = 0x8000;
    Bank *g = (Bank *)(base + off);
    Entry *e;

    if (self->unk2 == 1) {
        self->unk2 = 2;
        e = &g->unk228[self->unk8];
        if (e->unk2 == 4) {
            e->unk2 = 5;
        }
        e = &g->unk228[self->unkA];
        if (e->unk2 == 4) {
            e->unk2 = 5;
        }
        EventCam_Start_8004D3BC(0);
        g->unk100 = 7;
    }
    return 0;
}
