#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);

void func_800363C4(void) {
    Monkey *temp_s0;

    temp_s0 = D_800B4DC8_curMonkey;
    func_80033240(1);
    temp_s0->unk9A = 0;
    temp_s0->flags.w = temp_s0->flags.w | 0x80000;
}
