#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033020(void);

// Returns 0 (unk79 == 0), 0x380 (unk79 == 1) or 0x1C0 (flags bit19, or alerted with fewer than 2 lost-sight checks); func_80039C58 stores it in unk14C and Monkey_Draw adds unk14C to the model's texture offset.
s32 func_80039BB0(void) {
    s32 one;
    if ((D_800B4DC8_curMonkey->alerted == (one = 1) && func_80033020() - D_800B4DC8_curMonkey->flags.b[1] < 2) || ((D_800B4DC8_curMonkey->flags.w >> 19) & 1)) {
        return 0x1C0;
    }
    if (D_800B4DC8_curMonkey->alerted == 0) {
        return 0;
    } else if (D_800B4DC8_curMonkey->alerted == one) {
        return 0x380;
    }
}
