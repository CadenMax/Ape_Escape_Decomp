#include "ctx.h"

extern void SpecterLand_AddHitSphereEx_8013D77C(int a, int b, int c, int d, int e);

void SpecterLand_AddHitSphere_8013D890(int a, int b, int c, s16 d) {
    SpecterLand_AddHitSphereEx_8013D77C(a, b, c, 0, d);
}
