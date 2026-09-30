#include "ctx.h"
#include "zako.h"

extern void func_8013D2D0(void *);
extern void func_8013D3E4(Zako *);
extern void func_8013D43C(Zako *);

void func_8013D4D8(Zako *arg0) {
    u32 temp;

    temp = arg0->contact >> 0x1C;
    if (temp == 0xB) {
        func_8013D2D0(&arg0->posX);
        func_8013D3E4(arg0);
        return;
    }
    if (temp == 1) {
        func_8013D43C(arg0);
    }
}
