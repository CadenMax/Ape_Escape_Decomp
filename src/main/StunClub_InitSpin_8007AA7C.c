#include "ctx.h"

typedef struct Struct800F51E0 {
    s8 unk00[0x28];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern u16 D_800E555E_padRightFlick;

// // State-script op 4 entry 6 (D_800B035C_playerScriptCallbacks): starts a Stun Club spin, angle gadgets+0x28 = 0, speed +0x2A = 0x190 / 0x320 and accel +0x2C = -0x40 / -0x80 by D_800E555E_padRightFlick & 8 (StunClub_Update_8009A8E0 integrates them).
void StunClub_InitSpin_8007AA7C(void) {
    Struct800F51E0 *p;
    s16 var_v1;

    if (D_800E555E_padRightFlick & 8) {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x190;
        p->unk2A = var_v1;
        var_v1 = -0x40;
    } else {
        p = &D_800F51E0_gadgets;
        var_v1 = 0x320;
        p->unk2A = var_v1;
        var_v1 = -0x80;
    }
    p->unk28 = 0;
    p->unk2C = var_v1;
}
