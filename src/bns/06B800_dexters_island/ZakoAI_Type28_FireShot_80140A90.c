#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

extern ZakoType28Shot D_801440F0_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_80140A54(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_80140A90(Zako *ent, s32 height, s16 dist) {
    ZakoType28Shot *shot;
    s16 cs;
    s16 sn;
    s32 idx;

    idx = ZakoAI_Type28_FindFreeShot_80140A54();
    if (idx != -1) {
        shot = &D_801440F0_type28Shots[idx];
        cs = func_8002FC40(ent->heading);
        sn = func_8002FB70(ent->heading);
        shot->x = ent->posX + ((cs * dist) >> 12);
        shot->y = ent->posY - height;
        shot->z = ent->posZ + ((sn * dist) >> 12);
        shot->vx = cs / 48;
        shot->vz = sn / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = (s8)ent->slot;
    }
}
