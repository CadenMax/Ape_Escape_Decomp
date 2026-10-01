#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_800A3820(SVECTOR *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type09_Knockback_8013DB2C(Zako *z) {
    SVECTOR pos;
    SVECTOR v;
    s32 x;
    s32 y;
    s32 limit;
    s32 dz;
    s32 dx;
    s32 vz;
    s32 vx;

    Zako_StepSpeedRamp_80056DE4(z, 0, 0, -1);
    vx = (func_8002FC40(z->orbitAngle) * ((s16)z->unkA8 >> 3)) >> 12;
    vz = (func_8002FB70(z->orbitAngle) * ((s16)z->unkA8 >> 3)) >> 12;
    x = z->posX + vx;
    dx = x - z->homeX;
    dz = (z->posZ + vz) - z->homeZ;
    if (((dx * dx) + (dz * dz)) < (z->areaRadius * z->areaRadius)) {
        z->posX = x;
        z->posZ = z->posZ + vz;
        func_800A3820(&v, 0, 8);
        v.vx = z->posX;
        v.vy = z->posY;
        v.vz = z->posZ;
        pos = v;
        Effect_Spawn_80069918(9, &pos);
    }
    limit = z->homeY;
    y = z->posY + ((s16)z->velY >> 3);
    z->posY = y;
    z->velY = z->velY + 0xE;
    if (limit < y) {
        z->unkA8 = 0x140;
        z->posY = limit;
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
        z->state = 7;
        z->flags.w = z->flags.w & 0xFFFEFFFF;
        Obj_PlaySE_80055424(z, 0x2B);
        if (z->anim != 7) {
            z->anim = 7;
            z->animFrame = *(u16 *)((u8 *)z->animTable + z->anim * 4);
        }
    }
}
