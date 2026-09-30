#include "ctx.h"
#include "zako.h"

extern u32 D_800EC410;
extern u8 D_80141224[];
extern void func_800702E4(int a, u8 *b, int c, int d, void *e);

void func_80140110(Zako *arg0) {
    Zako *p = arg0;
    int tmp = p->unk78;
    if (D_800EC410 & 1) {
        func_800702E4(tmp, D_80141224, 1, 0, &p->dir);
    }
}
