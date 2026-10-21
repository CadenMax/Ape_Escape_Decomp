#include "ctx.h"
#include "zako.h"

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type4D_800542E0(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x5A;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x1C;
        z->hitAnim = 3;
        z->anim = 0;
        z->homeY -= 0xC8;
        z->posY = z->homeY;
        z->animFrame = *z->animTable;
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->state == 1) {
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        Zako_MoveAboveGround_80056400(z, 0x14);
    }

    Zako_PlayCycleSE_80054240(z);
}
