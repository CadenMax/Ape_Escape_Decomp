#include "ctx.h"

// No caller in this module or in main. bns.0B0000 has the same Pad_Vibrate wrapper (SpecterLand_Room56Boss_RumbleWeak) and does call it.
void SpecterLand_Room53Boss_RumbleWeak_8013D028(void) {
    Pad_Vibrate_8001418C(1, 0x3C, 2);
}
