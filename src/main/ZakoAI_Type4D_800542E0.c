#include "ctx.h"
#include "zako.h"

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type4D_800542E0(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x5A;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7EFD;
        arg0->viewRadius = 0x1C;
        arg0->hitAnim = 3;
        arg0->anim = 0;
        arg0->homeY -= 0xC8;
        arg0->posY = arg0->homeY;
        arg0->animFrame = *arg0->animTable;
        Zako_InitOrbit_80055F3C(arg0, 8);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->state == 1) {
        Zako_OrbitHome_80055E8C(arg0, 8);
        Zako_ReturnToHomeY_80055BBC(arg0, 8);
        Zako_MoveAboveGround_80056400(arg0, 0x14);
    }
    Zako_PlayCycleSE_80054240(arg0);
}
