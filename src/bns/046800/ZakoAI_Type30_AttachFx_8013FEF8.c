#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type30_AttachFx_8013FEF8(Zako *arg0) {
    Vec3s sp10;
    Vec3s *pos;

    pos = (Vec3s *)arg0->attach0;
    sp10.x = pos->x;
    sp10.y = pos->y + 0xDC;
    sp10.z = pos->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, 0);
}
