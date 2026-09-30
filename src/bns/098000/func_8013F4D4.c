#include "ctx.h"
#include "zako.h"

extern void func_8013F490(void);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void func_8013F4D4(Zako *arg0, s32 arg1) {
    if (arg0->unk7C != -1) {
        func_8013F490();
    }
    arg0->unk7C = Sound_AddLoopEntry_8008850C(arg1 | 0x7000, 0x1000, &arg0->posX);
}
