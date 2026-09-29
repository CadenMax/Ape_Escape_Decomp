#include "ctx.h"

typedef struct Unk800F51E0 {
    s8 unk0[0x88];
    s8 unk88;
} Unk800F51E0;

extern s8 D_800F51E0_gadgets[];

/* In the four button slots (D_800F51E0_gadgets+0x88), replaces gadget `arg0`
 * with `arg1`, so assigning a gadget to a new button swaps it with the old one. */
void Gadget_ReplaceOnButtons_800811D8(s32 arg0, s8 arg1) {
    Unk800F51E0 *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = (Unk800F51E0 *)&D_800F51E0_gadgets[i];
        if (p->unk88 == arg0) {
            p->unk88 = arg1;
        }
    }
}
