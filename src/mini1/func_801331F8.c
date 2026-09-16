#include "ctx.h"

typedef struct {
    u8 pad0[0x34];
    u8 unk34;
} Unk801806C0;

extern s16 D_801806DC;
extern Unk801806C0 D_801806C0;
extern s32 D_801806B8;

s16 func_801331F8(void) {
    return D_801806DC;
}

void func_80133208(s32 arg0) {
    Unk801806C0 *p = &D_801806C0;

    if (arg0 == 0) {
        p->unk34 = 0;
    } else {
        D_801806B8 = arg0;
        p->unk34 = 1;
    }
}
