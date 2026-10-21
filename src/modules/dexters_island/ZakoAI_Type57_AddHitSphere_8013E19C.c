#include "ctx.h"
#include "zako.h"

extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type57_AddHitSphere_8013E19C(Zako *z) {
    s32 hitFlags;

    hitFlags = 0;

    if (z->unkDD != 0) {
        hitFlags = 0xA00;
    }

    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2], hitFlags | 1, 0x201);
}
