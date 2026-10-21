#include "ctx.h"
#include "zako.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Effect_DrawGlow_8006AC50(Vec3s16 *pos, s32 arg1, s32 arg2);

void ZakoAI_Type1B_DrawLight_8013DEFC(Zako *z, s32 lit) {
    Vec3s16 glowPos;
    u32 flags;
    Vec3s16 *pos;

    flags = z->flags.w;
    pos = (Vec3s16 *)z->attach0;

    if ((flags >> 2) & 1) {
        z->flags.w = flags & ~0x2000;
        pos->x = z->posX;
        pos->z = z->posZ;
    } else {
        z->flags.w = flags | 0x2000;
    }

    glowPos.x = pos->x;
    glowPos.y = pos->y + 0xDC;
    glowPos.z = pos->z;
    Effect_DrawGlow_8006AC50(&glowPos, 2, lit != 0);
}
