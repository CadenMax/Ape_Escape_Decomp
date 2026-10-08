#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;                             // burst centre x (SVECTOR.vx)
    s16 vy;                             // burst centre y
    s16 vz;                             // burst centre z
    s16 unk6;
} Vec4s;

extern void *memset(void *dst, s32 val, s32 len);
extern void Effect_StartLightColumn_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnFX_8013ECE4(Zako *z) {
    Vec4s pos;
    Vec4s v;

    memset(&v, 0, 8);
    v.vx = z->posX;
    v.vy = z->posY;
    v.vz = z->posZ;
    pos = v;
    Effect_StartLightColumn_8006B37C(&pos);
}
