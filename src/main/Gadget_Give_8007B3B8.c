#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;

void Gadget_Give_8007B3B8(s32 arg0) {
    D_800F51E0_gadgets.owned = D_800F51E0_gadgets.owned | arg0;
}
