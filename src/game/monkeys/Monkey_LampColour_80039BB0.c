#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_LostSightLimit_80033020(void);

// Helmet-lamp CLUT offset: LAMP_YELLOW (flags bit 19, or alerted with at least one lost-sight check: Monkey_LostSightLimit() - flags.b[1] < 2), LAMP_BLUE (calm) or LAMP_RED (alerted); Monkey_UpdateLamp_80039C58 stores it in lampClut, which Monkey_Draw adds to the clut offset.
s32 Monkey_LampColour_80039BB0(void) {
    s32 one;
    if ((D_800B4DC8_curMonkey->alerted == (one = 1) && Monkey_LostSightLimit_80033020() - D_800B4DC8_curMonkey->flags.b[1] < 2) || ((D_800B4DC8_curMonkey->flags.w >> 19) & 1)) {
        return LAMP_YELLOW;
    }

    if (D_800B4DC8_curMonkey->alerted == 0) {
        return LAMP_BLUE;
    } else if (D_800B4DC8_curMonkey->alerted == one) {
        return LAMP_RED;
    }

    // alerted other than 0 or 1 falls off the end with no return value
}
