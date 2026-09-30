#include "ctx.h"
#include "zako.h"

typedef struct {
    short x;
    short y;
    short z;
    short pad;
} Vec3s;

extern void *func_800A3820(void *dst, int c, int n);
extern void Effect_BigBurst_8006B37C(Vec3s *v);

void ZakoAI_Type19_Burst_80140F20(Zako *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.x = arg0->posX;
    sp18.y = arg0->posY;
    sp18.z = arg0->posZ;
    sp10 = sp18;
    Effect_BigBurst_8006B37C(&sp10);
}
