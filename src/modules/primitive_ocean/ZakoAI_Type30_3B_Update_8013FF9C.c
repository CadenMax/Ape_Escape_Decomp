#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];
extern s32 D_80141868_type36FireSignal;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type30_FollowParent_8013FF44(Zako *, Zako *);
extern void ZakoAI_Type30_AttachEffect_8013FEF8(Zako *);

// serves types 0x30 and 0x3B (main's ZakoAI_Type30_3B handler slot); ZakoAI_Type36_Update spawns it as 0x3B
void ZakoAI_Type30_3B_Update_8013FF9C(Zako *z) {
    Zako *parent;

    parent = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        z->turnSpeed = 0x44;
        z->shadowSize = 0;
        z->flags.w |= 0x42000;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 6, 0x45);
        z->state = 1;
        z->anim = 0;
        z->animFrame = z->animTable[0];
        z->flags.w |= 8;
    }

    if (parent->state == 3) {
        Zako_Kill_80051EB8(z, 0);
    }

    ZakoAI_Type30_FollowParent_8013FF44(z, parent);
    ZakoAI_Type30_AttachEffect_8013FEF8(z);

    switch (z->state) {
    case 1:
        if (parent->state == 4) {
            z->state = 2;
            z->anim = 2;
            z->animFrame = z->animTable[4];
            Obj_PlaySE_80055424(z, 0x52);
        }
        break;
    case 2:
        if (z->animFrame >= z->animTable[z->anim * 2 + 1]) {
            D_80141868_type36FireSignal = 1;
            z->state = 3;
            z->anim = 1;
            z->animFrame = z->animTable[2];
        }
        break;
    case 3:
        if (parent->state != 2) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = z->animTable[0];
        }
        break;
    }
}
