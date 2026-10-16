#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern u16 D_800E555E_padRightFlick;

// State-script op 4 entry 6 (D_800B035C_playerScriptCallbacks): sets angle gadgets+0x28 = 0 (despite the name a stretch: StunClub_Update passes min(angle, 0x800) + 0x800 to StunClub_DrawModel as the club's y scale), speed +0x2A = 0x190 / 0x320 and accel +0x2C = -0x40 / -0x80 by D_800E555E_padRightFlick & 8 (StunClub_Update_8009A8E0 integrates them). Which in-game move this is has not been checked; the 360 spin of the help text is driven by spinHold (PlayerAct_ClubSpinStart).
void StunClub_InitSpin_8007AA7C(void) {
    Gadgets *p;
    s16 var_v1;

    if (D_800E555E_padRightFlick & 8) {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x190;
        p->u.stunClub.stretchSpeed = var_v1;
        var_v1 = -0x40;
    } else {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x320;
        p->u.stunClub.stretchSpeed = var_v1;
        var_v1 = -0x80;
    }
    p->u.stunClub.stretch = 0;
    p->u.stunClub.accel = var_v1;
}
