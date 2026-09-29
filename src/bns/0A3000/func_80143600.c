#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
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
} Actor;

typedef struct Big {
    u8 pad0[0x8228];
    Entry *entries;
} Big;

extern Big D_800EC410;
extern u8 *D_800B4E24;
extern s32 Save_ProgressByte_8009648C(s32);
extern void func_80015CE8(void *, s32);

s32 func_80143600(Actor *arg0) {
    Entry *p;

    p = &D_800EC410.entries[arg0->unk8];
    if (p->unk2 == 1 || Save_ProgressByte_8009648C(0xD) == 5) {
        arg0->unk2 = 2;
        func_80015CE8(D_800B4E24 + (arg0->unkC << 5), arg0->unkE);
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
