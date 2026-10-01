#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_BigBurst_8006B37C(Vec3s *arg0);

void ZakoAI_Type19_BurstFx_8013DDF8(Zako *z) {
    Vec3s pos;
    Vec3s tmp;

    func_800A3820(&tmp, 0, 8);
    tmp.x = z->posX;
    tmp.y = z->posY;
    tmp.z = z->posZ;
    pos = tmp;
    Effect_BigBurst_8006B37C(&pos);
}
