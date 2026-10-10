#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *, s32, s32);

void ZakoAI_Type30_DrawLampGlow_8013EE34(Zako *z) {
    Vec3s pos;
    Vec3s *att;

    att = (Vec3s *)z->attach1;
    pos.x = att->x;
    pos.y = att->y + 0xDC;
    pos.z = att->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 0);
}
