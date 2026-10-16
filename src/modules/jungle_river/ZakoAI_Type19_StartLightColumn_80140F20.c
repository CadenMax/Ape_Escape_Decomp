#include "ctx.h"
#include "zako.h"

typedef struct {
    short x;
    short y;
    short z;
    short pad;
} Vec3s;

extern void *memset(void *dst, int c, int n);
extern void Effect_StartLightColumn_8006B37C(Vec3s *v);

void ZakoAI_Type19_StartLightColumn_80140F20(Zako *z) {
    Vec3s pos;
    Vec3s v;

    memset(&v, 0, 8);
    v.x = z->posX;
    v.y = z->posY;
    v.z = z->posZ;
    pos = v;
    Effect_StartLightColumn_8006B37C(&pos);
}
