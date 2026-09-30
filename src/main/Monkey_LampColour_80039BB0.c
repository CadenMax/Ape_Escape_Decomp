#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_LostSightLimit_80033020(void);

// // Helmet-lamp texture offset: 0x1C0 (searching: flags bit 19, or alerted with fewer than 2 lost-sight checks), 0 (calm) or 0x380 (alerted); func_80039C58 stores it in lampTex, which Monkey_Draw adds to the clut offset.
s32 Monkey_LampColour_80039BB0(void) {
    s32 one;
    if ((D_800B4DC8_curMonkey->alerted == (one = 1) && Monkey_LostSightLimit_80033020() - D_800B4DC8_curMonkey->flags.b[1] < 2) || ((D_800B4DC8_curMonkey->flags.w >> 19) & 1)) {
        return 0x1C0;
    }
    if (D_800B4DC8_curMonkey->alerted == 0) {
        return 0;
    } else if (D_800B4DC8_curMonkey->alerted == one) {
        return 0x380;
    }
}
