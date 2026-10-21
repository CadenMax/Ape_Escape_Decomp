#include "ctx.h"
#include "zako.h"

typedef struct Anim88 {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Anim88;

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type0D_AimAtPlayer_8013D5C8(Zako *);
extern void ZakoAI_Type0D_CheckAttack_8013D574(Zako *);
extern void ZakoAI_Type0D_FireShot_8013D444(Zako *);
extern void ZakoAI_Type0D_MoveShot_8013D374(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

// ZAKO type 0x0D (level 27): sits 0xC8 above its spawn, aims at Spike and fires a shot (SE 0x62 windup, SE 0x4D) that travels for 0x32 frames.
void ZakoAI_Type0D_Update_8013D630(Zako *z) {
    s32 state;
    s32 anim;
    s32 countdown;
    s16 y;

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
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->flags.bits.rotMode = 2;
        z->animFrame = ((Anim88 *)z->animTable)->start;
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D5C8(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_CheckAttack_8013D574(z);
        }

        if (z->animFrame >= ((Anim88 *)z->animTable)[z->anim].end) {
            countdown = z->countdown;
            if (countdown != 0) {
                z->countdown = countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D444(z);
        anim = z->anim;
        if (z->animFrame >= ((Anim88 *)z->animTable)[anim].end) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = ((Anim88 *)z->animTable)->start;
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((Anim88 *)z->animTable)[2].start;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_8013D374(z);
    Zako_PlayCycleSE_80054240(z);
}
