#include "ctx.h"
#include "zako.h"

extern void func_80052600(void);
extern void func_80052884(Zako *);

void func_8014124C(Zako *actor) {
    if ((actor->contact >> 0x1C) == 0xB) {
        func_80052600();
        func_80052884(actor);
    }
}
