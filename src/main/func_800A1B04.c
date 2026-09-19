#include "ctx.h"

typedef struct {
    u8 pad0[0x34];
    u8 unk34;
} Unk800F7680;

extern s16 D_800F769C;
extern Unk800F7680 D_800F7680;
extern s32 D_800B4EAC;

s16 func_800A1B04(void) {
    return D_800F769C;
}

void func_800A1B14(s32 arg0) {
    Unk800F7680 *p = &D_800F7680;

    if (arg0 == 0) {
        p->unk34 = 0;
    } else {
        D_800B4EAC = arg0;
        p->unk34 = 1;
    }
}
