#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimFrame;

extern Zako D_800E6A20_zako[];
extern u16 D_800AE9D0_rand1;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type30_FollowParent_80140234(Zako *, Zako *);
extern void ZakoAI_Type30_AttachEffect_801401E8(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type30_Update_80140264(Zako *z) {
    Zako *parent;
    u32 rnd;
    s32 n;

    parent = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        z->turnSpeed = 0x44;
        z->shadowSize = 0;
        z->size = 0xC;
        z->flags.w |= 0x42000;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 6, 0x45);
        z->anim = 0;
        z->animFrame = ((AnimFrame *)z->animTable)->start;
        z->flags.w |= 8;
    }

    if (parent->size != 0) {
        z->size = 0xA;
    } else {
        z->size = 0;
    }

    if (parent->state == 6) {
        Zako_Kill_80051EB8(z, 0);
    }

    Zako_TurnToPlayer_8005698C(z);
    ZakoAI_Type30_FollowParent_80140234(z, parent);
    ZakoAI_Type30_AttachEffect_801401E8(z);

    if (z->countdown != 0) {
        z->countdown--;
        return;
    }

    if (z->animFrame == ((AnimFrame *)z->animTable)[z->anim].end) {
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        n = (rnd >> 8) & 3;
        switch (n) {
        case 0:
            z->anim = 2;
            z->animFrame = ((AnimFrame *)z->animTable)[2].start;
            Obj_Countdown_800558AC(z, 0x14);
            break;
        case 1:
            z->anim = 0;
            z->animFrame = ((AnimFrame *)z->animTable)[0].start;
            Obj_Countdown_800558AC(z, 0x14);
            break;
        case 2:
            z->anim = 1;
            z->animFrame = ((AnimFrame *)z->animTable)[1].start;
            Obj_Countdown_800558AC(z, 0x14);
            break;
        default:
            z->anim = 3;
            z->animFrame = ((AnimFrame *)z->animTable)[3].start;
            Obj_Countdown_800558AC(z, 0x14);
            break;
        }
    }
}
