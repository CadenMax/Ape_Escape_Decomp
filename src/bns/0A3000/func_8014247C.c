#include "ctx.h"

typedef struct Entry {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x1E];
} Entry;

typedef struct Obj {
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
    s16 unk16;
} Obj;

typedef struct Big {
    char pad0[0x8214];
    Entry *entries;
} Big;

extern s16 D_800AFB02;
extern Big D_800EC410;
extern s16 func_800879B8(s32, s32);

s32 func_8014247C(Obj *arg0) {
    s32 mode;
    Entry *e;

    mode = D_800AFB02;
    if (mode == 1) {
        arg0->unk2 = mode;
        e = &D_800EC410.entries[arg0->unk4];
        e->unk18 |= 0x8000;
    } else {
        arg0->unk2 = 0;
        arg0->unk16 = func_800879B8(1, 0x66);
    }
    arg0->unk6 = 0;
    return 0;
}
