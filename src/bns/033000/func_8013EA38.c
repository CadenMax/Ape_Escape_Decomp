#include "ctx.h"
#include "zako.h"

extern s32 D_80141158;
extern void func_8013E994(void);

void func_8013EA38(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 5) {
        D_80141158 = 1;
        func_8013E994();
        return;
    }
    if (arg0->state == 1) {
        arg0->state = 2;
    }
}
