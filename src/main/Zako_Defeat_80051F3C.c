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

void Zako_Defeat_80051F3C(Zako *arg0) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->posX;
    sp18.vy = arg0->posY;
    sp18.vz = arg0->posZ;
    sp10 = sp18;
    Zako_Kill_80051EB8(arg0, 1);
    if ((arg0->flags.b[3] & 3) == 2) {
        Effect_Spawn_80069918(0x102, &sp10);
        Obj_PlaySE_80055424(arg0, 0x6E);
    } else {
        Effect_Spawn_80069918(0x106, &sp10);
    }
    Zako_DropItems_8005218C(arg0);
}
