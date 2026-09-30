#include "ctx.h"
#include "zako.h"

extern void func_80140538(void);
extern void func_80052600(Zako *);
extern void func_80052884(Zako *);

void func_801405AC(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        func_80140538();
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
