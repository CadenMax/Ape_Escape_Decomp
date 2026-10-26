#include "ctx.h"

extern void Zako_AddHitSphere_8005815C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6);

// Zako_AddHitSphere(obj, radius, point, attack 0xB00, 0x200): attack 0xB00 makes Player_HandleContact grab Spike (player mode 7)
void Zako_AddGrabHitSphere_80058344(s32 obj, Vec3s *point, s16 radius) {
    Zako_AddHitSphere_8005815C(obj, radius, point->x, point->y, point->z, 0xB00, 0x200);
}
