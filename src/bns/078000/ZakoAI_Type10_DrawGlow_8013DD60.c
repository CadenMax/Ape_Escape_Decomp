#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *, s32, s32);

void ZakoAI_Type10_DrawGlow_8013DD60(Zako *self) {
    Vec3s pos;
    Vec3s *pt;

    pt = (Vec3s *)self->attach0;
    pos.x = pt->x;
    pos.y = pt->y + 0xDC;
    pos.z = pt->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}
