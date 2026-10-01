#include "ctx.h"

// Knockback hook of Type 0x6A. It sets prevAnim (+0xCE) to 4 when life is 0, else to 9. ZakoAI_Type6A_Update calls it while kbMode is set.
void ZakoAI_Type6A_SetPostKnockbackAnim_8013E824(u8 *p) {
    if (p[0x81] == 0) {
        p[0xCE] = 4;
    } else {
        p[0xCE] = 9;
    }
}
