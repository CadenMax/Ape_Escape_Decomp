#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;                             // column base x (SVECTOR.vx), passed to Effect_StartLightColumn_8006B37C
    s16 vy;                             // column base y
    s16 vz;                             // column base z
    s16 unk6;
} Vec4s;

extern void *memset(void *dst, s32 val, s32 len);
extern void Effect_StartLightColumn_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnEffect_8013ECE4(Zako *z) {
    Vec4s pos;
    Vec4s v;

    memset(&v, 0, 8);
    v.vx = z->posX;
    v.vy = z->posY;
    v.vz = z->posZ;
    pos = v;
    Effect_StartLightColumn_8006B37C(&pos);
}
