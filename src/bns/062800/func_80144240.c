#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} Entry;

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Arg;

typedef struct Big {
    u8 pad[0x8214];
    Entry *unk8214;
} Big;

extern Big D_800EC410;

s32 func_80144240(Arg *arg0) {
    Entry *e;

    e = &D_800EC410.unk8214[arg0->unk04];
    e->unk18 |= 0x8000;
    return 0;
}
