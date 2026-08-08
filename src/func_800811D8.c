#include "ctx.h"

typedef struct Unk800F51E0 {
    s8 unk0[0x88];
    s8 unk88;
} Unk800F51E0;

extern s8 D_800F51E0[];

void func_800811D8(s32 arg0, s8 arg1) {
    Unk800F51E0 *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = (Unk800F51E0 *)&D_800F51E0[i];
        if (p->unk88 == arg0) {
            p->unk88 = arg1;
        }
    }
}
