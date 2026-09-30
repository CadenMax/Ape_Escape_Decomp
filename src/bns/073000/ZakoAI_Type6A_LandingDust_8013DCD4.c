#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern u8 D_801411D0_landingDustRing[];

void ZakoAI_Type6A_LandingDust_8013DCD4(Zako *arg0) {
    Vec3s sp18;

    sp18.x = arg0->posX;
    sp18.y = arg0->posY - 0x1E;
    sp18.z = arg0->posZ;
    Effect_SpawnRings_800702E4(&sp18, D_801411D0_landingDustRing, 1, 0, 0);
}
