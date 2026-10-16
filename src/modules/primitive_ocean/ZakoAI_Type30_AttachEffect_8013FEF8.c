#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type30_AttachEffect_8013FEF8(Zako *z) {
    Vec3s glow;
    Vec3s *pos;

    pos = (Vec3s *)z->attach0;
    glow.x = pos->x;
    glow.y = pos->y + 0xDC;
    glow.z = pos->z;
    Effect_DrawGlow_8006AC50(&glow, 2, 0);
}
