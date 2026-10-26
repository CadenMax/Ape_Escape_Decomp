#include "ctx.h"
#include "zako.h"

extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 Target_Add_8007CDE8(void *target);

void Zako_Respawn_80056B04(Zako *z, Vec3i *pos, s16 parent) {
    z->flags.w |= 0x10;

    if (pos != 0) {
        z->posX = pos->x;
        z->posY = pos->y;
        z->posZ = pos->z;
    } else {
        z->posX = z->homeX;
        z->posY = z->homeY;
        z->posZ = z->homeZ;
    }

    z->state = 1;
    z->life = 1;
    z->parent = parent;
    z->flags.w &= ~8;
    z->animFrame = 0;
    z->anim = 0;
    z->flags.w &= ~2;
    if ((z->flags.w >> 14) & 1) {
        Collision_Set_80071EA4(4, &z->posX, (s32) z);

        if ((z->flags.w >> 27) & 1) {
            Target_Add_8007CDE8(&z->rootTrans);
        }
    }
}
