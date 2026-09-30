#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void func_800331D0();

void func_8003614C(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    if (p->action != 0x3E) {
        p->moveTime = 0;
        p->moveLen = 0x32;
        p->action = 0x3E;
        p->unkEC = p->nodeHistory[1];
        func_800331D0(p, 0x3E);
    }
}
