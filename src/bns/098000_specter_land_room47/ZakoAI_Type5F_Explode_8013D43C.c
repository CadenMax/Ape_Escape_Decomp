#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(int, s16 *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_AddHitSphere_8005815C(Zako *, int, s16, s16, s32, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, int);
extern void ZakoAI_Type5F_StopLoopSE_8013D3B4(Zako *);

void ZakoAI_Type5F_Explode_8013D43C(Zako *z) {
    s16 pos[3];

    pos[0] = z->posX;
    pos[1] = z->posY;
    pos[2] = z->posZ;
    Effect_Spawn_80069918(0x102, pos);
    Obj_PlaySE_80055424(z, 0x6E);
    Zako_AddHitSphere_8005815C(z, 0x12C, z->rootTrans[0], z->rootTrans[1] - 0x64, z->rootTrans[2], 0x201, 0x201);
    Zako_Kill_80051EB8(z, 1);
    ZakoAI_Type5F_StopLoopSE_8013D3B4(z);
}
