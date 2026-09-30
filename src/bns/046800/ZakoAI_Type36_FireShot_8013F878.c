#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Weapon_Spawn_80059324(SVECTOR *, Zako *, s32, SVECTOR *);

void ZakoAI_Type36_FireShot_8013F878(Zako *arg0, s32 arg1) {
    SVECTOR sp10;
    SVECTOR sp18;

    if (arg1 == 0) {
        sp18.vx = arg0->dir.vx / 32;
        sp18.vy = arg0->dir.vy / 32;
        sp18.vz = arg0->dir.vz / 32;
        sp10.vx = arg0->posX + ((arg0->dir.vx * 45) >> 9);
        sp10.vy = arg0->posY - 0xBE;
        sp10.vz = arg0->posZ + ((arg0->dir.vz * 45) >> 9);
        Obj_PlaySE_80055424(arg0, 0x58);
        Weapon_Spawn_80059324(&sp10, arg0, 1, &sp18);
    } else if (arg1 == 2) {
        Obj_PlaySE_80055424(arg0, 0x58);
    }
}
