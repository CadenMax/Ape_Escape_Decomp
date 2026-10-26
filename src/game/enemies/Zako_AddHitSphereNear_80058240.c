#include "ctx.h"
#include "zako.h"

s32 Zako_AddHitSphereNear_80058240(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, px, py, pz, (radius + 0x200)) != 0) {
        return 0;
    }

    return (s32)Zako_AddHitSphere_8005815C(z, radius, px, py, pz, attack, collFlags);
}
