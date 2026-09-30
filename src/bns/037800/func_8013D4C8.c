#include "ctx.h"
#include "zako.h"

extern int func_8005830C(Zako *, int);
extern void func_80051E54(Zako *);

int func_8013D4C8(Zako *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
        func_80051E54(arg0);
        arg0->turnLeft = 0;
    }
}
