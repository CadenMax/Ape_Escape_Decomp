#include "ctx.h"
#include "zako.h"

extern void EnemyShot_Spawn_80059324(SVECTOR *, Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type25_Fire_8013E3AC(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX + ((z->dir.vx * 65) >> 10);
    pos.vy = z->posY + 0x64;
    pos.vz = z->posZ + ((z->dir.vz * 65) >> 10);
    EnemyShot_Spawn_80059324(&pos, z, 0xA, 1);
    Obj_PlaySE_80055424(z, 0x64);
    Effect_Spawn_80069918(7, &pos);
}
