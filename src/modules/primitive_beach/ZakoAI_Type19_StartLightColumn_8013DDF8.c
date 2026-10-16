#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;

extern void *memset(void *dst, s32 val, s32 len);
extern void Effect_StartLightColumn_8006B37C(Vec3s *arg0);

void ZakoAI_Type19_StartLightColumn_8013DDF8(Zako *z) {
    Vec3s pos;
    Vec3s tmp;

    memset(&tmp, 0, 8);
    tmp.x = z->posX;
    tmp.y = z->posY;
    tmp.z = z->posZ;
    pos = tmp;
    Effect_StartLightColumn_8006B37C(&pos);
}
