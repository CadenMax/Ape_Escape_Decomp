#include "ctx.h"
#include "zako.h"

extern void func_8013D7B8(void);
extern void func_80052600(Zako *);
extern void func_80052884(Zako *);

void func_8013D810(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        func_8013D7B8();
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
