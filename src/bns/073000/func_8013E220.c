#include "ctx.h"
#include "zako.h"

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013E220(Zako *arg0) {
    if (arg0->unk7C == -1) {
        arg0->unk7C = func_8008850C(0x7066, 0x1000, &arg0->posX);
    }
}
