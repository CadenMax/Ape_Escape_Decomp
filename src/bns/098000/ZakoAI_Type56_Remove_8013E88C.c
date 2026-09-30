#include "ctx.h"
#include "collision.h"

extern void Zako_Kill_80051EB8(int, int);
extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);
extern void ZakoAI_Type56_SatellitesExplodeAll_8013E730(void);

extern CollisionShape D_80140D00_upperCollider;
extern SVECTOR D_80140D38_upperTarget;

void ZakoAI_Type56_Remove_8013E88C(int z) {
    Zako_Kill_80051EB8(z, 0);
    Collision_Remove_80072078(&D_80140D00_upperCollider);
    Target_Remove_8007CE24(&D_80140D38_upperTarget);
    ZakoAI_Type56_SatellitesExplodeAll_8013E730();
}
