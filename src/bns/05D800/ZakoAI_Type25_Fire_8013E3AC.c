#include "ctx.h"
#include "zako.h"

extern void Weapon_Spawn_80059324(SVECTOR *, Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type25_Fire_8013E3AC(Zako *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->posX + ((arg0->dir.vx * 65) >> 10);
    sp10.vy = arg0->posY + 0x64;
    sp10.vz = arg0->posZ + ((arg0->dir.vz * 65) >> 10);
    Weapon_Spawn_80059324(&sp10, arg0, 0xA, 1);
    Obj_PlaySE_80055424(arg0, 0x64);
    Effect_Spawn_80069918(7, &sp10);
}
