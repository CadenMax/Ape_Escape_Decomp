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
} Actor;

typedef struct TableEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} TableEntry;

typedef struct Thing {
    s16 unk0[11];
    s16 unk16;
    s16 unk18[4];
} Thing;

extern u8 D_800EC410[];
extern Thing *D_800B4E24;
extern void func_80015CE8(Thing *, s32);

s32 func_8013D3C4(Actor *arg0) {
    u8 *base;
    TableEntry *entry;
    s32 temp;
    s32 idx;
    s32 sub;

    base = D_800EC410;
    entry = &(*(TableEntry **)(base + 0x8228))[arg0->unk8];
    if (arg0->unk2 == 0) {
        temp = entry->unk2;
        if (temp == 1) {
            arg0->unk2 = temp;
            idx = arg0->unkC;
            if (idx >= 0) {
                sub = arg0->unkE;
                if (sub >= 0) {
                    func_80015CE8(&D_800B4E24[idx], sub);
                } else {
                    D_800B4E24[idx].unk16 = 0;
                }
            }
        }
    }
    return 0;
}
