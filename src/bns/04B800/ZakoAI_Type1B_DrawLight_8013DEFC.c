#include "ctx.h"
#include "zako.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Effect_DrawGlow_8006AC50(Vec3s16 *pos, s32 arg1, s32 arg2);

void ZakoAI_Type1B_DrawLight_8013DEFC(Zako *arg0, s32 arg1) {
    Vec3s16 sp10;
    u32 flags;
    Vec3s16 *pos;

    flags = arg0->flags.w;
    pos = (Vec3s16 *)arg0->attach0;
    if ((flags >> 2) & 1) {
        arg0->flags.w = flags & ~0x2000;
        pos->x = arg0->posX;
        pos->z = arg0->posZ;
    } else {
        arg0->flags.w = flags | 0x2000;
    }
    sp10.x = pos->x;
    sp10.y = pos->y + 0xDC;
    sp10.z = pos->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, arg1 != 0);
}
