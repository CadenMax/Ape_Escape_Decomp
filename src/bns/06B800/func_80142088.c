#include "ctx.h"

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
    s16 unk12;
    s16 unk14;
} Actor;

typedef struct Entry {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    s16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
} Entry;

typedef struct Node {
    u32 *unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
} Node;

extern u8 D_800EC410[];
extern Node *D_800B4E24;

s32 func_80142088(Actor *arg0) {
    u8 *base;
    Entry *e;
    int temp;
    int idx;

    base = D_800EC410;
    e = *(Entry **)(base + 0x8214) + arg0->unk4;
    e->unk24 = e->unk0;
    e->unk26 = e->unk2;
    e->unk28 = e->unk4;
    temp = arg0->unk14;
    if (temp == 4) {
        arg0->unk2 = temp;
        arg0->unk6 = 0;
        arg0->unkA = 0;
        idx = e->unkE;
        if (idx >= 0) {
            *D_800B4E24[idx].unk0 |= 0x2000;
        }
    } else {
        arg0->unk2 = 1;
        idx = e->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        e->unk18 |= 0x8000;
    }
    return 0;
}
