#include "ctx.h"

typedef struct Entry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[0x20];
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u8 pad28[0x10];
} Entry;

typedef struct Chunk {
    /* 0x000 */ u8 pad0[0x214];
    /* 0x214 */ Entry *list;
    /* 0x218 */ u8 pad218[0x8000 - 0x218];
} Chunk;

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
} Actor;

extern Chunk D_800EC410[];
extern s32 D_80144630;

s32 func_8013E704(Actor *arg0) {
    Entry *entry;

    entry = D_800EC410[1].list + arg0->unk4;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk10 = entry->unk0;
    arg0->unk12 = entry->unk2;
    arg0->unk14 = entry->unk4;
    D_80144630 = -1;
    entry->unk26 = entry->unk2;
    return 0;
}
