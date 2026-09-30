#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern s32 D_80141868_type36FireSignal;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type30_FollowParent_8013FF44(Zako *, Zako *);
extern void ZakoAI_Type30_AttachFx_8013FEF8(Zako *);

void ZakoAI_Type30_Update_8013FF9C(Zako *arg0) {
    Zako *e;

    e = &D_800E6A20_zako[arg0->parent];
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->turnSpeed = 0x44;
        arg0->shadowSize = 0;
        arg0->flags.w |= 0x42000;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 6, 0x45);
        arg0->state = 1;
        arg0->anim = 0;
        arg0->animFrame = arg0->animTable[0];
        arg0->flags.w |= 8;
    }
    if (e->state == 3) {
        Zako_Kill_80051EB8(arg0, 0);
    }
    ZakoAI_Type30_FollowParent_8013FF44(arg0, e);
    ZakoAI_Type30_AttachFx_8013FEF8(arg0);
    switch (arg0->state) {
    case 1:
        if (e->state == 4) {
            arg0->state = 2;
            arg0->anim = 2;
            arg0->animFrame = arg0->animTable[4];
            Obj_PlaySE_80055424(arg0, 0x52);
        }
        break;
    case 2:
        if (arg0->animFrame >= arg0->animTable[arg0->anim * 2 + 1]) {
            D_80141868_type36FireSignal = 1;
            arg0->state = 3;
            arg0->anim = 1;
            arg0->animFrame = arg0->animTable[2];
        }
        break;
    case 3:
        if (e->state != 2) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = arg0->animTable[0];
        }
        break;
    }
}
