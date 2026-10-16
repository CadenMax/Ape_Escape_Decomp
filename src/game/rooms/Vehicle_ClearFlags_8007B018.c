#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;

// Room_Enter: clears D_800F51E0_gadgets.vehicleFlags.
void Vehicle_ClearFlags_8007B018(void) {
    D_800F51E0_gadgets.vehicleFlags = 0;
}
