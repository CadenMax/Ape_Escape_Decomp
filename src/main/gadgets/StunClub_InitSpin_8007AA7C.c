#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern u16 D_800E555E_padRightFlick;

// State-script op 4 entry 6 (D_800B035C_playerScriptCallbacks): starts a Stun Club spin, angle gadgets+0x28 = 0, speed +0x2A = 0x190 / 0x320 and accel +0x2C = -0x40 / -0x80 by D_800E555E_padRightFlick & 8 (StunClub_Update_8009A8E0 integrates them). Probably the help text's "360 attack" ("Swing the Club around for a 360 attack!", PAL .bin 0xC9C88).
void StunClub_InitSpin_8007AA7C(void) {
    Gadgets *p;
    s16 var_v1;

    if (D_800E555E_padRightFlick & 8) {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x190;
        p->u.stunClub.speed = var_v1;
        var_v1 = -0x40;
    } else {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x320;
        p->u.stunClub.speed = var_v1;
        var_v1 = -0x80;
    }
    p->u.stunClub.angle = 0;
    p->u.stunClub.accel = var_v1;
}
