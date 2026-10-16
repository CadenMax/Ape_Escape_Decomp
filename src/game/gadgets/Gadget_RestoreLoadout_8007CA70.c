#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern u8 D_800EC392_heldGadget;

void Gadget_RestoreLoadout_8007CA70(void) {
    D_800F51E0_gadgets.buttons[0] = D_800F51E0_gadgets.savedButtons[0];
    D_800F51E0_gadgets.buttons[1] = D_800F51E0_gadgets.savedButtons[1];
    D_800F51E0_gadgets.buttons[2] = D_800F51E0_gadgets.savedButtons[2];
    D_800F51E0_gadgets.buttons[3] = D_800F51E0_gadgets.savedButtons[3];
    D_800EC392_heldGadget = *(u8 *)&D_800F51E0_gadgets.savedHeld;
}
