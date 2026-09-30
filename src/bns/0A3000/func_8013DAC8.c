#include "ctx.h"
#include "zako.h"

extern u32 D_800EC410;
extern void func_8013D9A8(Zako *);

void func_8013DAC8(Zako *arg0, u8 arg1, void *arg2) {
    if (((D_800EC410 % 5) == 0) || ((D_800EC410 % 17) == 0)) {
        func_8013D9A8(arg0);
    }
}
