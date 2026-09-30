#include "ctx.h"
#include "zako.h"

extern s32 D_80142000_hitSphereCooldown;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type3F_AddBodyHitSphere_8013EF34(Zako *arg0) {
    s32 var_t0;
    s32 var_v1;

    if (D_80142000_hitSphereCooldown != 0) {
        D_80142000_hitSphereCooldown -= 1;
        return;
    }
    if (Zako_PopHitResult_8005830C(arg0, 1) == 6) {
        if (arg0->state != 0x11) {
            D_80142000_hitSphereCooldown = 0xA;
        }
        return;
    }
    if (((arg0->flags.w >> 1) & 1) != 0) {
        return;
    }
    var_t0 = 0x101;
    if (arg0->state == 0x11) {
        var_t0 = 0x203;
        var_v1 = 0x801;
    } else {
        var_v1 = 0x800;
    }
    arg0->hit[1] = Zako_AddHitSphere_8005815C(arg0, 0x104, (s16)arg0->posX, (s16)(arg0->posY - 0x190), (s16)arg0->posZ, var_v1, var_t0);
}
