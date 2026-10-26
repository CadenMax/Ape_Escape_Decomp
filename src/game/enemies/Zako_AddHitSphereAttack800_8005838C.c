#include "ctx.h"
#include "zako.h"

// Zako_AddHitSphere(obj, radius, point, attack 0x800, collFlags); callers are dash / slide-until-crash spheres (0x800 is also the only attack that hurts type 0x05, ZakoAI_Type05_21_31_CheckHit)
void Zako_AddHitSphereAttack800_8005838C(s32 obj, Vec3s *point, s16 radius, s16 collFlags) {
    Zako_AddHitSphere_8005815C((Zako *)obj, radius, point->x, point->y, point->z, 0x800, collFlags);
}
