#include "ctx.h"
#include "zako.h"

extern void func_80072078(void *);
extern void func_8007CE24(void *);

void Zako_DisableCollision_80051E54(Zako *arg0) {
    u32 temp_v0;

    if ((arg0->flags.w & 0x4002) == 0x4000) {
        func_80072078(&arg0->posX);
        temp_v0 = arg0->flags.w | 2;
        arg0->flags.w = temp_v0;
        if ((temp_v0 >> 0x1B) & 1) {
            func_8007CE24(arg0->rootTrans);
        }
    }
}
