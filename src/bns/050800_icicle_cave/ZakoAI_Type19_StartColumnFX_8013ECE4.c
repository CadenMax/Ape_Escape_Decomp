#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;                             // burst centre x (SVECTOR.vx)
    s16 vy;                             // burst centre y
    s16 vz;                             // burst centre z
    s16 unk6;
} Vec4s;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_BigBurst_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnFX_8013ECE4(Zako *z) {
    Vec4s pos;
    Vec4s v;

    func_800A3820(&v, 0, 8);
    v.vx = z->posX;
    v.vy = z->posY;
    v.vz = z->posZ;
    pos = v;
    Effect_BigBurst_8006B37C(&pos);
}
