#include "ctx.h"
#include "zako.h"

// Zako_AddHitSphere(obj, radius, point, attack 0xB00, 0x200): attack 0xB00 makes Player_HandleContact grab Spike (player mode 7)
void Zako_AddGrabHitSphere_80058344(s32 obj, Vec3s *point, s16 radius) {
    Zako_AddHitSphere_8005815C((Zako *)obj, radius, point->x, point->y, point->z, 0xB00, 0x200);
}
