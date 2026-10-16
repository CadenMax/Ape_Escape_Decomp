#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;

// Resets the Stun Club state gadgets+0x24..+0x50 (angle/speed/accel +0x28..+0x2C = 0, +0x48 = -1, +0x4A = 0x1000); Gadget_Switch runs it when switching to gadget 0 from another gadget.
void StunClub_ResetState_8007AAC4(void) {
    D_800F51E0_gadgets.u.stunClub.voice = -1;
    D_800F51E0_gadgets.u.stunClub.unk24 = 0;
    D_800F51E0_gadgets.u.stunClub.stretch = 0;
    D_800F51E0_gadgets.u.stunClub.stretchSpeed = 0;
    D_800F51E0_gadgets.u.stunClub.accel = 0;
    D_800F51E0_gadgets.u.stunClub.unk4A = 0x1000;
    D_800F51E0_gadgets.u.stunClub.hitA = 0;
    D_800F51E0_gadgets.u.stunClub.hitB = 0;
}
