#include "ctx.h"

typedef struct Unk8013D000 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8013D000;

typedef struct Entry8013D000 {
    s8 pad0[0x16];
    s16 unk16;
} Entry8013D000;

typedef struct Big8013D000 {
    s8 pad0[0x8228];
    Entry8013D000 *unk8228;
} Big8013D000;

extern Big8013D000 D_800EC410;

extern s32 func_8008FD10(s16, Unk8013D000 *);

s32 func_8013D000(Unk8013D000 *arg0) {
    Entry8013D000 *ptr = &D_800EC410.unk8228[arg0->unk8];

    if (ptr->unk16 > arg0->unkA) {
        func_8008FD10(arg0->unkE, arg0);
        func_8008FD10(arg0->unk10, arg0);
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
