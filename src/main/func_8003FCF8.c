#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void func_80035DF8(void);

void func_8003FCF8(void) {
    Monkey *p;
    s32 temp;
    s32 res;

    p = D_800B4DC8_curMonkey;
    temp = p->hopBaseY + (p->unk92 * 6) * p->unk92;
    p->posY = temp;
    res = func_80043420(p->posX, temp + 0x32, p->posZ);
    if (res < p->posY) {
        func_80035DF8();
        D_800B4DC8_curMonkey->posY = res;
    }
    D_800B4DC8_curMonkey->unk92++;
}
