#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;

// In the four button slots (D_800F51E0_gadgets+0x88), replaces gadget `from`
// with `to`, so assigning a gadget to a new button swaps it with the old one.
void Gadget_ReplaceOnButtons_800811D8(s32 from, s8 to) {
    Gadgets *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        p = (Gadgets *)((s8 *)&D_800F51E0_gadgets + i);
        if (p->buttons[0] == from) {
            p->buttons[0] = to;
        }
    }
}
