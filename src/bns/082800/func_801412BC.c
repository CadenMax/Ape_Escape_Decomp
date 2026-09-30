#include "ctx.h"
#include "zako.h"

extern s32 func_80140FA0(Zako *arg0);
extern void func_80141290(Zako *arg0);

s32 func_801412BC(Zako *arg0) {
    if (func_80140FA0(arg0) == 0) {
        func_80141290(arg0);
        arg0->state = 1;
        return 1;
    }
    return 0;
}
