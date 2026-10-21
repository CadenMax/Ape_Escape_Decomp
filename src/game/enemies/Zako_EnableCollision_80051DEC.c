#include "ctx.h"
#include "zako.h"

extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Target_Add_8007CDE8(void *);

void Zako_EnableCollision_80051DEC(Zako *z) {
    u32 flags;

    if ((z->flags.w & 0x4002) == 0x4002) {
        Collision_Set_80071EA4(4, &z->posX, z);
        flags = z->flags.w & ~2;
        z->flags.w = flags;

        if ((flags >> 0x1B) & 1) {
            Target_Add_8007CDE8(&z->rootTrans);
        }
    }
}
