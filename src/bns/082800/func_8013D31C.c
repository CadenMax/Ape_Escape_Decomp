#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s8 pad[0x14];
} Entry;

typedef struct Thing {
    s8 pad[0x16];
    s16 unk16;
    s8 pad2[8];
} Thing;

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

extern u8 D_800EC410[];
extern Thing *D_800B4E24;
extern void func_80015CE8(Thing *, s32);

s32 func_8013D31C(Actor *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    Entry *e;
    u8 *base;

    base = D_800EC410;
    arg0->unk6 = 0;
    e = (Entry *)(*(u8 **)(base + 0x8228) + arg0->unk8 * 0x18);
    if (e->unk2 == 0) {
        arg0->unk2 = 0;
    } else {
        temp_a0 = arg0->unkC;
        arg0->unk2 = 1;
        if (temp_a0 >= 0) {
            temp_a1 = arg0->unkE;
            if (temp_a1 >= 0) {
                func_80015CE8(&D_800B4E24[temp_a0], temp_a1);
            } else {
                D_800B4E24[temp_a0].unk16 = 0;
            }
        }
    }
    return 0;
}
