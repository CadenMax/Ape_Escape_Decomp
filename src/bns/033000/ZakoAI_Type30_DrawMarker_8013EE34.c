#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *, s32, s32);

void ZakoAI_Type30_DrawMarker_8013EE34(Zako *arg0) {
    Vec3s sp10;
    Vec3s *p;

    p = (Vec3s *)arg0->attach1;
    sp10.x = p->x;
    sp10.y = p->y + 0xDC;
    sp10.z = p->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, 0);
}
