#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(int, s16 *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_AddHitSphere_8005815C(Zako *, int, s16, s16, s32, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, int);
extern void ZakoAI_Type5F_StopLoopSE_8013D3B4(Zako *);

void ZakoAI_Type5F_Explode_8013D43C(Zako *arg0) {
    s16 sp[3];

    sp[0] = arg0->posX;
    sp[1] = arg0->posY;
    sp[2] = arg0->posZ;
    Effect_Spawn_80069918(0x102, sp);
    Obj_PlaySE_80055424(arg0, 0x6E);
    Zako_AddHitSphere_8005815C(arg0, 0x12C, arg0->rootTrans[0], arg0->rootTrans[1] - 0x64, arg0->rootTrans[2], 0x201, 0x201);
    Zako_Kill_80051EB8(arg0, 1);
    ZakoAI_Type5F_StopLoopSE_8013D3B4(arg0);
}
