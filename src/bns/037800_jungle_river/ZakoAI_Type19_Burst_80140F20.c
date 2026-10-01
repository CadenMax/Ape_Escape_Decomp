#include "ctx.h"
#include "zako.h"

typedef struct {
    short x;
    short y;
    short z;
    short pad;
} Vec3s;

extern void *func_800A3820(void *dst, int c, int n);
extern void Effect_BigBurst_8006B37C(Vec3s *v);

void ZakoAI_Type19_Burst_80140F20(Zako *z) {
    Vec3s pos;
    Vec3s v;

    func_800A3820(&v, 0, 8);
    v.x = z->posX;
    v.y = z->posY;
    v.z = z->posZ;
    pos = v;
    Effect_BigBurst_8006B37C(&pos);
}
