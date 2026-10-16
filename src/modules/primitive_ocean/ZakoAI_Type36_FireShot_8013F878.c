#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void EnemyShot_Spawn_80059324(SVECTOR *, Zako *, s32, SVECTOR *);

void ZakoAI_Type36_FireShot_8013F878(Zako *z, s32 phase) {
    SVECTOR pos;
    SVECTOR vel;

    if (phase == 0) {
        vel.vx = z->dir.vx / 32;
        vel.vy = z->dir.vy / 32;
        vel.vz = z->dir.vz / 32;
        pos.vx = z->posX + ((z->dir.vx * 45) >> 9);
        pos.vy = z->posY - 0xBE;
        pos.vz = z->posZ + ((z->dir.vz * 45) >> 9);
        Obj_PlaySE_80055424(z, 0x58);
        EnemyShot_Spawn_80059324(&pos, z, 1, &vel);
    } else if (phase == 2) {
        Obj_PlaySE_80055424(z, 0x58);
    }
}
