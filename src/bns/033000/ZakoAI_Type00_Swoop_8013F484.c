#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type00_GrabPoint_8013F300(Zako *, s16 *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void func_80030200(s16 *, s16 *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 ZakoAI_Type00_IsSpikeInGrab_8013F3A4(Zako *);
extern void ZakoAI_Type00_FlapSE_8013F100(Zako *);

void ZakoAI_Type00_Swoop_8013F484(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp10[3];
    s16 sp18[3];
    s32 temp;
    s32 sum;
    s32 dist;

    ZakoAI_Type00_GrabPoint_8013F300(arg0, sp18);
    temp = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    sum = temp + 0x1F4;
    dist = (sum - arg0->posY) >> 2;
    if (dist >= 0x33) {
        dist = 0x32;
    }
    arg0->velY = dist;
    sp10[0] = arg0->scaleX - sp18[0];
    sp10[1] = 0;
    sp10[2] = arg0->scaleZ - sp18[2];
    if (sp10[0] * sp10[0] + sp10[2] * sp10[2] >= 0xE11) {
        func_80030200(sp10, sp10);
        arg0->velX = (sp10[0] * 15) >> 10;
        arg0->velZ = (sp10[2] * 15) >> 10;
    } else {
        arg0->velX = sp10[0];
        arg0->velZ = sp10[2];
    }
    Obj_ApplyVelocity_80055510(arg0);
    if (ZakoAI_Type00_IsSpikeInGrab_8013F3A4(arg0) != 0) {
        arg0->state = 4;
        arg0->orbitAngle = 0;
        arg0->flags.w |= 1;
    } else if (temp < arg0->posY - 0x1B4) {
        arg0->state = 4;
        arg0->flags.w &= ~1;
    }
    ZakoAI_Type00_FlapSE_8013F100(arg0);
}
