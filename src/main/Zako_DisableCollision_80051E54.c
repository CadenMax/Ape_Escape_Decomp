#include "ctx.h"
#include "zako.h"

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

void Zako_DisableCollision_80051E54(Zako *arg0) {
    u32 temp_v0;

    if ((arg0->flags.w & 0x4002) == 0x4000) {
        Collision_Remove_80072078(&arg0->posX);
        temp_v0 = arg0->flags.w | 2;
        arg0->flags.w = temp_v0;
        if ((temp_v0 >> 0x1B) & 1) {
            Target_Remove_8007CE24(arg0->rootTrans);
        }
    }
}
