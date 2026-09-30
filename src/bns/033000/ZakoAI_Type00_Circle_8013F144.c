#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Math_Sqrt_800465A4(s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type00_Circle_8013F144(Zako *arg0) {
    s32 temp;
    s16 z;
    s32 dist;

    arg0->orbitAngle = (arg0->orbitAngle + 0xB) % 0x1000;
    temp = (func_8002FC40(arg0->orbitAngle) * arg0->areaRadius) >> 12;
    arg0->velX = arg0->homeX + temp - arg0->posX;
    arg0->velZ = arg0->homeZ + ((func_8002FB70(arg0->orbitAngle) * arg0->areaRadius) >> 12) - arg0->posZ;
    z = (u16)arg0->homeY + 0x1F4 - arg0->posY;
    arg0->velY = z;
    dist = Math_Sqrt_800465A4(arg0->velX * arg0->velX + arg0->velZ * arg0->velZ + z * z);
    if (dist >= 0x15) {
        dist = 0x14;
    }
    Zako_SetMoveDir_80055544(arg0, &arg0->velX, dist, 0);
    Obj_ApplyVelocity_80055510(arg0);
}
