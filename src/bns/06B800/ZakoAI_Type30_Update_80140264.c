#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

extern Zako D_800E6A20_zako[];
extern u16 D_800AE9D0_rand1;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type30_FollowParent_80140234(Zako *, Zako *);
extern void ZakoAI_Type30_AttachFx_801401E8(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type30_Update_80140264(Zako *arg0) {
    Zako *sp;
    u32 rnd;
    s32 n;

    sp = &D_800E6A20_zako[arg0->parent];
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->turnSpeed = 0x44;
        arg0->shadowSize = 0;
        arg0->size = 0xC;
        arg0->flags.w |= 0x42000;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 6, 0x45);
        arg0->anim = 0;
        arg0->animFrame = ((AnimFrame *)arg0->animTable)->unk0;
        arg0->flags.w |= 8;
    }
    if (sp->size != 0) {
        arg0->size = 0xA;
    } else {
        arg0->size = 0;
    }
    if (sp->state == 6) {
        Zako_Kill_80051EB8(arg0, 0);
    }
    Zako_TurnToPlayer_8005698C(arg0);
    ZakoAI_Type30_FollowParent_80140234(arg0, sp);
    ZakoAI_Type30_AttachFx_801401E8(arg0);
    if (arg0->countdown != 0) {
        arg0->countdown--;
        return;
    }
    if (arg0->animFrame == ((AnimFrame *)arg0->animTable)[arg0->anim].unk2) {
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        n = (rnd >> 8) & 3;
        switch (n) {
        case 0:
            arg0->anim = 2;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[2].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        case 1:
            arg0->anim = 0;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[0].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        case 2:
            arg0->anim = 1;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[1].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        default:
            arg0->anim = 3;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[3].unk0;
            Obj_Countdown_800558AC(arg0, 0x14);
            break;
        }
    }
}
