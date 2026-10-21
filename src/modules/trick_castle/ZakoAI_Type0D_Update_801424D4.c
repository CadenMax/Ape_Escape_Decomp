#include "ctx.h"
#include "zako.h"

typedef struct Anim88 {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Anim88;


extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type0D_AimAtPlayer_8014246C(Zako *);
extern void ZakoAI_Type0D_StartAttack_80142418(Zako *);
extern void ZakoAI_Type0D_FireShot_801422E8(Zako *);
extern void ZakoAI_Type0D_MoveShot_80142218(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type0D_Update_801424D4(Zako *z) {
    s32 state;
    s32 anim;
    s32 countdown;
    s16 homeY;

    if (!z->flags.bits.init) {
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
        z->posY = homeY;
        z->flags.bits.rotMode = 2;
        z->animFrame = z->animTable[0];
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8014246C(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_StartAttack_80142418(z);
        }

        if (z->animFrame >= ((Anim88 *)z->animTable)[z->anim].end) {
            countdown = z->countdown;
            if (countdown != 0) {
                z->countdown = countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_801422E8(z);
        anim = z->anim;
        if (z->animFrame >= ((Anim88 *)z->animTable)[anim].end) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = z->animTable[0];
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((Anim88 *)z->animTable)[2].start;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_80142218(z);
    Zako_PlayCycleSE_80054240(z);
}
