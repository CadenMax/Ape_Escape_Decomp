#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern u8 D_801411D0_landingDustRing[];

void ZakoAI_Type6A_LandingDust_8013DCD4(Zako *self) {
    Vec3s pos;

    pos.x = self->posX;
    pos.y = self->posY - 0x1E;
    pos.z = self->posZ;
    Effect_SpawnRings_800702E4(&pos, D_801411D0_landingDustRing, 1, 0, 0);
}
