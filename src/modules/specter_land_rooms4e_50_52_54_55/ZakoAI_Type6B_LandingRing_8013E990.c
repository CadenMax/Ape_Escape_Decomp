#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u8 D_80144118_landingRing[];
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);

void ZakoAI_Type6B_LandingRing_8013E990(Zako *z) {
    Vec3s pos;

    pos.x = z->posX;
    pos.y = z->posY - 0x1E;
    pos.z = z->posZ;
    Effect_SpawnRings_800702E4(&pos, D_80144118_landingRing, 1, 0, 0);
}
