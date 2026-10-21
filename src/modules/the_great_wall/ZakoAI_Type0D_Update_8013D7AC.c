#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;


extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type0D_AimAtPlayer_8013D744(Zako *);
extern void ZakoAI_Type0D_StartAttack_8013D6F0(Zako *);
extern void ZakoAI_Type0D_FireShot_8013D5C0(Zako *);
extern void ZakoAI_Type0D_MoveShot_8013D4F0(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type0D_Update_8013D7AC(Zako *z) {
    u16 homeY;
    int state;
    int anim;

    if (z->flags.bits.init == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 0x64;
        z->hitAnim = 3;
        z->drops = 5;
        z->countdown = 0;
        z->anim = 0;
        homeY = z->homeY - 0xC8;
        z->homeY = homeY;
        z->posY = (s16) homeY;
        z->flags.bits.rotMode = 2;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D744(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D6F0(z);
        }

        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            if (z->countdown != 0) {
                z->countdown = z->countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D5C0(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimEntry *)z->animTable)[anim].end) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = ((AnimEntry *)z->animTable)[0].start;
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_8013D4F0(z);
    Zako_PlayCycleSE_80054240(z);
}
