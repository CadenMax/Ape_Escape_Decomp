#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

extern void Effect_DrawGlow_8006AC50(Vec3u16 *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type10_DrawGlow_8013DC84(Zako *arg0) {
    Vec3u16 sp10;
    Vec3u16 *ptr;

    ptr = (Vec3u16 *)arg0->attach0;
    sp10.x = ptr->x;
    sp10.y = ptr->y + 0xDC;
    sp10.z = ptr->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, 1);
}
