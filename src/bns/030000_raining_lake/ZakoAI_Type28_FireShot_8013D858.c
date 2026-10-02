#include "ctx.h"
#include "zako.h"

typedef struct Unk8013F2A0 {
    s16 x;                              // 0x00 position (ZakoType28Shot.x)
    s16 y;                              // 0x02 (ZakoType28Shot.y)
    s16 z;                              // 0x04 (ZakoType28Shot.z)
    s16 vx;                             // 0x06 velocity (ZakoType28Shot.vx)
    s16 vy;                             // 0x08 (ZakoType28Shot.vy)
    s16 vz;                             // 0x0A (ZakoType28Shot.vz)
    s16 timer;                          // 0x0C frames alive; 0 = free (ZakoType28Shot.timer)
    s16 owner;                          // 0x0E slot of the firing zako (ZakoType28Shot.owner)
    u8 pad10[4];
} Unk8013F2A0;

extern Unk8013F2A0 D_8013F2A0_type28Shots[];

extern s32 ZakoAI_Type28_FindFreeShot_8013D81C(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_8013D858(Zako *z, s32 height, s16 dist) {
    s32 idx;
    Unk8013F2A0 *p;
    s16 sn;
    s16 cs;

    idx = ZakoAI_Type28_FindFreeShot_8013D81C(z);
    if (idx != -1) {
        p = &D_8013F2A0_type28Shots[idx];
        sn = func_8002FC40(z->heading);
        cs = func_8002FB70(z->heading);
        p->x = z->posX + ((sn * dist) >> 12);
        p->y = z->posY - height;
        p->z = z->posZ + ((cs * dist) >> 12);
        p->vx = sn / 48;
        p->vz = cs / 48;
        p->vy = -0x28;
        p->timer = p->timer + 1;
        p->owner = z->slot;
    }
}
