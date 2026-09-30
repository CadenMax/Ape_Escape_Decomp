#include "ctx.h"
#include "zako.h"

extern void func_8013DF40(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);

s32 func_8013DFEC(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        func_8013DF40(arg0);
    } else if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        func_8013DF40(arg0);
        arg0->drops = 0x63;
    } else {
        return 0;
    }
    return 1;
}
