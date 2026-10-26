#include "ctx.h"

extern void Zako_AddHitSphere_8005815C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6);

// Zako_AddHitSphere(obj, radius, point, attack 0x800, collFlags); callers are dash / slide-until-crash spheres (0x800 is also the only attack that hurts type 0x05, ZakoAI_Type05_21_31_CheckHit)
void Zako_AddHitSphereAttack800_8005838C(s32 obj, Vec3s *point, s16 radius, s16 collFlags) {
    Zako_AddHitSphere_8005815C(obj, radius, point->x, point->y, point->z, 0x800, collFlags);
}
