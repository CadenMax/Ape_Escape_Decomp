#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);

void func_80035FAC(void) {
    D_800B4DC8_curMonkey->unkEC = (s16) D_800B4DC8_curMonkey->nodeHistory[1];
    func_80033240(0x35);
}
