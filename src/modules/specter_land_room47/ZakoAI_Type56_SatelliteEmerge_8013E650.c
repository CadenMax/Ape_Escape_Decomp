#include "ctx.h"
#include "amusec1boss.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Type56Satellite D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Type56Satellite *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void ZakoAI_Type56_SatelliteAddCollision_8013E2C4(Type56Satellite *);

void ZakoAI_Type56_SatelliteEmerge_8013E650(s32 boss, s32 arg1) {
    Type56Satellite *p;
    s32 idx;
    Vec3s pos;

    idx = arg1 / 5;
    arg1 = 5 - (arg1 % 5);
    p = &D_80140A60_satellites[idx];
    p->size = arg1;
    p->state = 1;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(p, 0);

    if (arg1 == 5) {
        pos.x = (u16)p->posX;
        pos.y = (u16)p->posY;
        pos.z = (u16)p->posZ;
        Effect_Spawn_80069918(5, &pos);
        ZakoAI_Type56_SatelliteAddCollision_8013E2C4(p);
        p->timer = idx * 0x33;
    }
}
