#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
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
    Entry *unk8228;
} Big;

extern Big D_800EC410;
extern s16 D_800AFB02;

s32 func_801423C8(Obj *arg0) {
    s32 temp;
    Entry *e;

    e = (Entry *)((u32)D_800EC410.unk8228 + arg0->unk8 * sizeof(Entry));
    temp = e->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
        D_800AFB02 = temp;
    } else {
        arg0->unk2 = 0;
        D_800AFB02 = 0;
    }
    arg0->unk6 = 0;
    return 0;
}
