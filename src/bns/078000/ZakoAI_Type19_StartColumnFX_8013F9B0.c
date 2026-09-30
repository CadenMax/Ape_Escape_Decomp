#include "ctx.h"
#include "zako.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void Effect_BigBurst_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnFX_8013F9B0(Zako *arg0) {
    Vec4s b;
    Vec4s a;

    func_800A3820(&a, 0, 8);
    a.x = arg0->posX;
    a.y = arg0->posY;
    a.z = arg0->posZ;
    b = a;
    Effect_BigBurst_8006B37C(&b);
}
