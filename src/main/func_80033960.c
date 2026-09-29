#include "ctx.h"

typedef struct Unk800E55B0 {
    u8 unk0[0x7A];
    u8 unk7A;
} Unk800E55B0;

extern Unk800E55B0 *D_800E55B0_nearMonkeys[];

s32 func_80033960(s16 arg0) {
    s32 ret;
    Unk800E55B0 *ptr;

    ret = 0;
    if (arg0 < 4) {
        ptr = D_800E55B0_nearMonkeys[arg0];
        if (ptr != 0) {
            ret = ptr->unk7A == 4;
        }
    }
    return ret;
}
