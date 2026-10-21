#include "ctx.h"
#include "zako.h"

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

void Zako_DisableCollision_80051E54(Zako *z) {
    u32 flags;

    if ((z->flags.w & 0x4002) == 0x4000) {
        Collision_Remove_80072078(&z->posX);
        flags = z->flags.w | 2;
        z->flags.w = flags;

        if ((flags >> 0x1B) & 1) {
            Target_Remove_8007CE24(z->rootTrans);
        }
    }
}
