#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Math_Sqrt_800465A4(s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type00_Circle_8013F144(Zako *z) {
    s32 dx;
    s16 dy;
    s32 dist;

    z->orbitAngle = (z->orbitAngle + 0xB) % 0x1000;
    dx = (func_8002FC40(z->orbitAngle) * z->areaRadius) >> 12;
    z->velX = z->homeX + dx - z->posX;
    z->velZ = z->homeZ + ((func_8002FB70(z->orbitAngle) * z->areaRadius) >> 12) - z->posZ;
    dy = (u16)z->homeY + 0x1F4 - z->posY;
    z->velY = dy;
    dist = Math_Sqrt_800465A4(z->velX * z->velX + z->velZ * z->velZ + dy * dy);
    if (dist >= 0x15) {
        dist = 0x14;
    }
    Zako_SetMoveDir_80055544(z, &z->velX, dist, 0);
    Obj_ApplyVelocity_80055510(z);
}
