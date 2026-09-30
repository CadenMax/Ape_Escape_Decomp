#include "ctx.h"
#include "zako.h"

extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Target_Add_8007CDE8(void *);

void Zako_EnableCollision_80051DEC(Zako *arg0) {
    u32 temp;

    if ((arg0->flags.w & 0x4002) == 0x4002) {
        Collision_Set_80071EA4(4, &arg0->posX, arg0);
        temp = arg0->flags.w & ~2;
        arg0->flags.w = temp;
        if ((temp >> 0x1B) & 1) {
            Target_Add_8007CDE8(&arg0->rootTrans);
        }
    }
}
