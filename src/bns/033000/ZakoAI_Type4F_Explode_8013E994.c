#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, s16 *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type4F_Explode_8013E994(Zako *arg0) {
    s16 sp[3];

    sp[0] = arg0->posX;
    sp[1] = arg0->posY;
    sp[2] = arg0->posZ;
    Effect_Spawn_80069918(0x102, sp);
    Zako_Kill_80051EB8(arg0, 0);
    arg0->kbMode = 0;
    arg0->flags.w = arg0->flags.w & 0xFFEFFFFF;
    Obj_PlaySE_80055424(arg0, 0x6E);
    Zako_AddHitSphereNear_80058240(arg0, 0x12C, (s16)arg0->posX, (s16)arg0->posY, (s16)arg0->posZ, 0x201, 0x202);
}
