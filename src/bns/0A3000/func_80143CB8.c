#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    u8 pad[0x14];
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

s32 func_80143CB8(Obj *arg0) {
    Entry *p;
    s32 temp;

    p = D_800EC410.unk8228 + arg0->unk8;
    temp = p->unk2;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
