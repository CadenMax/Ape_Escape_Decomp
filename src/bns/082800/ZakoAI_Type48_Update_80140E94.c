#include "ctx.h"
#include "zako.h"

extern void func_80058154(Zako *, s16);
extern s16 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type48_CheckHit_80140DAC(Zako *);

// ZAKO type 0x48 (D_800AF430_zakoHandlers direct): follows its path with 30 life; only hits whose shape has unk24 & 0xFF00 == 0x800 hurt it, others play SE 0x67 and push back.
void ZakoAI_Type48_Update_80140E94(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->turnSpeed = 0x5B;
        arg0->shadowSize = 0xDC;
        arg0->radius = 0xDC;
        arg0->viewRadius = 0x1AE;
        arg0->size = 0xD;
        arg0->life = 0x1E;
        arg0->hitAnim = 1;
        arg0->drops = 1;
        arg0->collFlags = -0x7EFF;
        arg0->weight = 0xA;
        arg0->attack = 0;
        arg0->anim = 0;
        arg0->flags.w &= ~0x1000;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->state == 1) {
        Zako_FollowPath_800585F0(arg0, Zako_AnimPhaseWave_80056030(arg0, 0x12, 2, 0), 0, 0);
        if (arg0->turnLeft == 0) {
            Obj_ApplyVelocity_80055510(arg0);
        }
    }
    ZakoAI_Type48_CheckHit_80140DAC(arg0);
}
