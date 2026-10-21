#include "ctx.h"
#include "zako.h"

extern s32 D_80142000_hitSphereCooldown;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type3F_AddBodyHitSphere_8013EF34(Zako *z) {
    s32 collFlags;
    s32 attack;

    if (D_80142000_hitSphereCooldown != 0) {
        D_80142000_hitSphereCooldown -= 1;
        return;
    }

    if (Zako_PopHitResult_8005830C(z, 1) == 6) {
        if (z->state != 0x11) {
            D_80142000_hitSphereCooldown = 0xA;
        }

        return;
    }

    if (((z->flags.w >> 1) & 1) != 0) {
        return;
    }

    collFlags = 0x101;

    if (z->state == 0x11) {
        collFlags = 0x203;
        attack = 0x801;
    } else {
        attack = 0x800;
    }

    z->hit[1] = Zako_AddHitSphere_8005815C(z, 0x104, (s16)z->posX, (s16)(z->posY - 0x190), (s16)z->posZ, attack, collFlags);
}
