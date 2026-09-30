#include "ctx.h"
#include "zako.h"

extern void func_800702E4(int, void *, int, int, void *);
extern int D_80141278;

void ZakoAI_Type10_DiveBurst_801400D4(Zako *arg0) {
    int x;
    x = arg0->attach1;
    func_800702E4(x, &D_80141278, 1, 0, &arg0->dir);
}
