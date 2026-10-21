#include "ctx.h"
#include "zako.h"

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s16 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type48_CheckHit_80140DAC(Zako *);

// ZAKO type 0x48 (D_800AF430_zakoHandlers direct): follows its path with 30 life; only hits whose shape has unk24 & 0xFF00 == 0x800 hurt it, others play SE 0x67 and spawn deflect sparks.
void ZakoAI_Type48_Update_80140E94(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->turnSpeed = 0x5B;
        z->shadowSize = 0xDC;
        z->radius = 0xDC;
        z->height = 0x1AE;
        z->size = 0xD;
        z->life = 0x1E;
        z->hitAnim = 1;
        z->drops = 1;
        z->collFlags = -0x7EFF;
        z->weight = 0xA;
        z->attack = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->state == 1) {
        Zako_FollowPath_800585F0(z, Zako_AnimPhaseWave_80056030(z, 0x12, 2, 0), 0, 0);

        if (z->turnLeft == 0) {
            Obj_ApplyVelocity_80055510(z);
        }
    }

    ZakoAI_Type48_CheckHit_80140DAC(z);
}
