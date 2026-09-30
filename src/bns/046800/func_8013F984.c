#include "ctx.h"
#include "zako.h"

extern void func_80052058(Zako *, s32);
extern void func_80051E54(Zako *);

void func_8013F984(Zako *arg0) {
    arg0->state = 3;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    func_80052058(arg0, 0x9F);
    arg0->unk5E = 1;
    func_80051E54(arg0);
}
