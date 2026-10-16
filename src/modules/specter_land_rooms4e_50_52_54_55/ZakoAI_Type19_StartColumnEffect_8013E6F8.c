#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx, vy, vz, pad;
} Vec3s;

extern void *memset(void *dst, s32 c, s32 n);
extern void Effect_StartLightColumn_8006B37C(Vec3s *v);

void ZakoAI_Type19_StartColumnEffect_8013E6F8(Zako *z) {
    Vec3s pos;
    Vec3s base;

    memset(&base, 0, 8);
    base.vx = z->posX;
    base.vy = z->posY;
    base.vz = z->posZ;
    pos = base;
    Effect_StartLightColumn_8006B37C(&pos);
}
