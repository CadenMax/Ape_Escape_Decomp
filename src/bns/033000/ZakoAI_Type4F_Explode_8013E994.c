#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, s16 *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type4F_Explode_8013E994(Zako *z) {
    s16 pos[3];

    pos[0] = z->posX;
    pos[1] = z->posY;
    pos[2] = z->posZ;
    Effect_Spawn_80069918(0x102, pos);
    Zako_Kill_80051EB8(z, 0);
    z->kbMode = 0;
    z->flags.w = z->flags.w & 0xFFEFFFFF;
    Obj_PlaySE_80055424(z, 0x6E);
    Zako_AddHitSphereNear_80058240(z, 0x12C, (s16)z->posX, (s16)z->posY, (s16)z->posZ, 0x201, 0x202);
}
