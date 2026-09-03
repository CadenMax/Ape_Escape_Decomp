#include "ctx.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Thing;

typedef struct Entry {
    s8 unk0[0x16];
    s16 unk16;
} Entry;

typedef struct Big {
    s8 pad[0x8228];
    s8 *unk8228;
} Big;

extern Big D_800EC410;

extern s32 func_8004BD2C(s32, Thing *);

s32 func_8013DE4C(Thing *arg0) {
    s32 temp;
    s32 cond;
    Entry *p;

    temp = arg0->unk8;
    p = (Entry *)(D_800EC410.unk8228 + temp * 0x18);
    cond = p->unk16 < arg0->unkA;
    arg0->unk2 = 0;
    if (!cond) {
        arg0->unk2 = 2;
        func_8004BD2C(temp, arg0);
    }
    return 0;
}
