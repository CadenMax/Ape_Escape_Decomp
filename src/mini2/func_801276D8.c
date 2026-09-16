#include "ctx.h"

typedef struct {
    u8 pad0[0x34];
    u8 unk34;
} Unk80170F00;

extern s16 D_80170F1C;
extern Unk80170F00 D_80170F00;
extern s32 D_80170EF8;

s16 func_801276D8(void) {
    return D_80170F1C;
}

void func_801276E8(s32 arg0) {
    Unk80170F00 *p = &D_80170F00;

    if (arg0 == 0) {
        p->unk34 = 0;
    } else {
        D_80170EF8 = arg0;
        p->unk34 = 1;
    }
}
