#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

extern void Effect_DrawGlow_8006AC50(Vec3u16 *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type10_DrawGlow_8013DC84(Zako *z) {
    Vec3u16 pos;
    Vec3u16 *attach;

    attach = (Vec3u16 *)z->attach0;
    pos.x = attach->x;
    pos.y = attach->y + 0xDC;
    pos.z = attach->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}
