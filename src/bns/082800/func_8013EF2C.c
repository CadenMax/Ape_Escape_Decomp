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

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

typedef struct Big {
    u8 pad[0x8228];
    Entry *entries;
} Big;

extern Big D_800EC410;

s32 func_8013EF2C(Obj *arg0) {
    Entry *e;
    s32 temp;

    e = D_800EC410.entries + arg0->unk8;
    temp = e->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
