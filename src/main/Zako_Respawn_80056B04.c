#include "ctx.h"
#include "zako.h"

typedef struct Vec56B04 {
    s32 x;
    s32 y;
    s32 z;
} Vec56B04;

extern void Collision_Set_80071EA4(s32, void *, s32);
extern void Target_Add_8007CDE8(void *);

void Zako_Respawn_80056B04(Zako *arg0, Vec56B04 *arg1, s16 arg2) {
    arg0->flags.w |= 0x10;
    if (arg1 != 0) {
        arg0->posX = arg1->x;
        arg0->posY = arg1->y;
        arg0->posZ = arg1->z;
    } else {
        arg0->posX = arg0->homeX;
        arg0->posY = arg0->homeY;
        arg0->posZ = arg0->homeZ;
    }
    arg0->state = 1;
    arg0->life = 1;
    arg0->parent = arg2;
    arg0->flags.w &= ~8;
    arg0->animFrame = 0;
    arg0->anim = 0;
    arg0->flags.w &= ~2;
    if ((arg0->flags.w >> 14) & 1) {
        Collision_Set_80071EA4(4, &arg0->posX, (s32) arg0);
        if ((arg0->flags.w >> 27) & 1) {
            Target_Add_8007CDE8(&arg0->rootTrans);
        }
    }
}
