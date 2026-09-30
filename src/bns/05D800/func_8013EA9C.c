#include "ctx.h"
#include "zako.h"

extern s32 func_8008850C(s32 arg0, s32 arg1, void *arg2);

void func_8013EA9C(Zako *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = func_8008850C(0x705D, 0x1000, &obj->posX);
    }
}
