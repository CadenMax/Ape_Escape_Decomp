#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    s16 x;                              // 0x00 position (ZakoType28Shot.x)
    s16 y;                              // 0x02 (ZakoType28Shot.y)
    s16 z;                              // 0x04 (ZakoType28Shot.z)
    s16 vx;                             // 0x06 velocity (ZakoType28Shot.vx)
    s16 vy;                             // 0x08 (ZakoType28Shot.vy)
    s16 vz;                             // 0x0A (ZakoType28Shot.vz)
    u16 timer;                          // 0x0C frames alive; 0 = free (ZakoType28Shot.timer)
    s16 owner;                          // 0x0E slot of the firing zako (ZakoType28Shot.owner)
    s32 unk10;
} Entry;

extern Entry D_80141758_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_8013EDF4(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type28_SpawnShot_8013EE30(Zako *z, s32 height, s16 dist) {
    Entry *shot;
    s32 slot;
    s16 sn;
    s16 cs;

    slot = ZakoAI_Type28_FindFreeShot_8013EDF4();
    if (slot != -1) {
        shot = &D_80141758_type28Shots[slot];
        sn = func_8002FC40(z->heading);
        cs = func_8002FB70(z->heading);
        shot->x = z->posX + ((sn * dist) >> 12);
        shot->y = z->posY - height;
        shot->z = z->posZ + ((cs * dist) >> 12);
        shot->vx = sn / 48;
        shot->vz = cs / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = z->slot;
    }
}
