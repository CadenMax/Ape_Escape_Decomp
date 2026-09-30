#include "ctx.h"
#include "zako.h"

extern int func_80141A20(int arg0);
extern void func_80141A40(s16 *arg0, int arg1);

void func_80141A98(Zako *arg0) {
    arg0->rotX += func_80141A20(arg0->unkA8 - arg0->scaleX) * 20;
    func_80141A40(&arg0->rotX, 0x17C);
    arg0->scaleX = arg0->unkA8;
}
