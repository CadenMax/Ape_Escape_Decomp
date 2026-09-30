#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx, vy, vz, pad;
} Vec3s;

extern void *func_800A3820(void *dst, s32 c, s32 n);
extern void Effect_BigBurst_8006B37C(Vec3s *v);

void ZakoAI_Type19_StartColumnFX_8013E6F8(Zako *arg0) {
    Vec3s sp10;
    Vec3s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->posX;
    sp18.vy = arg0->posY;
    sp18.vz = arg0->posZ;
    sp10 = sp18;
    Effect_BigBurst_8006B37C(&sp10);
}
