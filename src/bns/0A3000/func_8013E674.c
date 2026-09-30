#include "ctx.h"
#include "zako.h"

extern s32 func_8008850C(s32, s32, void *);

void func_8013E674(Zako *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = func_8008850C(0x705D, 0x1000, &obj->posX);
    }
}
