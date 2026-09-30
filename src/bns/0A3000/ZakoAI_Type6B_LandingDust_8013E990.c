#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u8 D_80144118_landingDustRing[];
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);

void ZakoAI_Type6B_LandingDust_8013E990(Zako *arg0) {
    Vec3s sp18;

    sp18.x = arg0->posX;
    sp18.y = arg0->posY - 0x1E;
    sp18.z = arg0->posZ;
    Effect_SpawnRings_800702E4(&sp18, D_80144118_landingDustRing, 1, 0, 0);
}
