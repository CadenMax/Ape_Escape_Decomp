#include "ctx.h"

extern void SpecterLand_Room56Boss_AddHitSphere_8013D33C(int a, int b, int c, int d, int e);

void SpecterLand_Room56Boss_AddHitSphereNoAttack_8013D450(int a, int b, int c, s16 d) {
    SpecterLand_Room56Boss_AddHitSphere_8013D33C(a, b, c, 0, d);
}
