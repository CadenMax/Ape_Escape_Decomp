#include "ctx.h"
#include "zako.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern void *memset(void *dst, s32 c, s32 n);
extern void Effect_StartLightColumn_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnEffect_8013F9B0(Zako *self) {
    Vec4s b;
    Vec4s a;

    memset(&a, 0, 8);
    a.x = self->posX;
    a.y = self->posY;
    a.z = self->posZ;
    b = a;
    Effect_StartLightColumn_8006B37C(&b);
}
