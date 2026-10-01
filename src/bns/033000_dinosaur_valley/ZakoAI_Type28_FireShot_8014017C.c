#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

extern ZakoType28Shot D_801411A0_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_80140140(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_8014017C(Zako *z, s32 height, s16 reach) {
    s32 idx;
    ZakoType28Shot *shot;
    s16 c;
    s16 s;

    idx = ZakoAI_Type28_FindFreeShot_80140140();
    if (idx != -1) {
        shot = &D_801411A0_type28Shots[idx];
        c = func_8002FC40(z->heading);
        s = func_8002FB70(z->heading);
        shot->x = z->posX + ((c * reach) >> 12);
        shot->y = z->posY - height;
        shot->z = z->posZ + ((s * reach) >> 12);
        shot->vx = c / 48;
        shot->vz = s / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = z->slot;
    }
}
