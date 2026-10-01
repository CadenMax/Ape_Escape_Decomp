#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *func_800A3820(void *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

void Zako_Defeat_80051F3C(Zako *z) {
    Vec8 pos;
    Vec8 v;

    func_800A3820(&v, 0, 8);
    v.vx = z->posX;
    v.vy = z->posY;
    v.vz = z->posZ;
    pos = v;
    Zako_Kill_80051EB8(z, 1);
    if ((z->flags.b[3] & 3) == 2) {
        Effect_Spawn_80069918(0x102, &pos);
        Obj_PlaySE_80055424(z, 0x6E);
    } else {
        Effect_Spawn_80069918(0x106, &pos);
    }
    Zako_DropItems_8005218C(z);
}
