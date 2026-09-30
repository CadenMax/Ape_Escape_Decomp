#include "ctx.h"
#include "zako.h"

extern void func_8013E284(Zako *);

void func_8013E2D8(Zako *arg0) {
    if (arg0->unkCF == 4) {
        arg0->state = 5;
        arg0->anim = 5;
        arg0->animFrame = arg0->animTable[10];
        arg0->life = 0;
        arg0->unkCF = 0;
        func_8013E284(arg0);
    }
}
