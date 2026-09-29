#include "ctx.h"

typedef struct Entry {
    s8 unk00[0x32];
    s16 unk32;
    s8 unk34[0x4];
} Entry;

typedef struct Arg0 {
    s8 unk00[0x4];
    s16 unk04;
    s8 unk06[0x2];
    s16 unk08;
} Arg0;

typedef struct Big {
    s8 pad[0x8214];
    Entry *ptr;
} Big;

extern Big D_800EC410;
extern void Sound_PlaySE_800878D0(s32);

s32 func_80141CD4(Arg0 *arg0) {
    s16 idx;
    Entry *e;

    idx = arg0->unk04;
    e = &D_800EC410.ptr[idx];
    if (e->unk32 == arg0->unk08) {
        Sound_PlaySE_800878D0(0x78);
    }
    return 0;
}
