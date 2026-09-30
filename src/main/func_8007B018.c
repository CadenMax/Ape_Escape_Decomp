#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;

// Room_Enter: clears D_800F51E0_gadgets.stageObjFlags.
void func_8007B018(void) {
    D_800F51E0_gadgets.stageObjFlags = 0;
}
