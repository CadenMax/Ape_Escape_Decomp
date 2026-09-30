#include "ctx.h"
#include "monkey.h"
extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033020(void);

s32 func_80039BB0(void) {
    s32 one;
    if ((D_800B4DC8_curMonkey->unk79 == (one = 1) && func_80033020() - D_800B4DC8_curMonkey->flags.b[1] < 2) || ((D_800B4DC8_curMonkey->flags.w >> 19) & 1)) {
        return 0x1C0;
    }
    if (D_800B4DC8_curMonkey->unk79 == 0) {
        return 0;
    } else if (D_800B4DC8_curMonkey->unk79 == one) {
        return 0x380;
    }
}
