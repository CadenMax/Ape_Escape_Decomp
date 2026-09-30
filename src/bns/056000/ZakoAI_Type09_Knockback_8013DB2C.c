#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_800A3820(SVECTOR *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type09_Knockback_8013DB2C(Zako *p) {
    SVECTOR sp10;
    SVECTOR sp18;
    s32 x;
    s32 y;
    s32 limit;
    s32 dz;
    s32 dx;
    s32 vz;
    s32 vx;

    Zako_StepSpeedRamp_80056DE4(p, 0, 0, -1);
    vx = (func_8002FC40(p->orbitAngle) * ((s16)p->unkA8 >> 3)) >> 12;
    vz = (func_8002FB70(p->orbitAngle) * ((s16)p->unkA8 >> 3)) >> 12;
    x = p->posX + vx;
    dx = x - p->homeX;
    dz = (p->posZ + vz) - p->homeZ;
    if (((dx * dx) + (dz * dz)) < (p->areaRadius * p->areaRadius)) {
        p->posX = x;
        p->posZ = p->posZ + vz;
        func_800A3820(&sp18, 0, 8);
        sp18.vx = p->posX;
        sp18.vy = p->posY;
        sp18.vz = p->posZ;
        sp10 = sp18;
        Effect_Spawn_80069918(9, &sp10);
    }
    limit = p->homeY;
    y = p->posY + ((s16)p->velY >> 3);
    p->posY = y;
    p->velY = p->velY + 0xE;
    if (limit < y) {
        p->unkA8 = 0x140;
        p->posY = limit;
        p->velZ = 0;
        p->velY = 0;
        p->velX = 0;
        p->state = 7;
        p->flags.w = p->flags.w & 0xFFFEFFFF;
        Obj_PlaySE_80055424(p, 0x2B);
        if (p->anim != 7) {
            p->anim = 7;
            p->animFrame = *(u16 *)((u8 *)p->animTable + p->anim * 4);
        }
    }
}
