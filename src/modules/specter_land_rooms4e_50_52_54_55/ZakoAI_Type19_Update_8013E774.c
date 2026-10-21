#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type19_StartLoopSE_8013E674(Zako *);
extern void ZakoAI_Type19_StartColumnEffect_8013E6F8(Zako *);
extern void ZakoAI_Type19_StopLoopSE_8013E6B4(Zako *);

void ZakoAI_Type19_Update_8013E774(Zako *z) {
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 0xFA;
        z->height = 0x200;
        z->loopSE = -1;
        z->state = 1;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
        Zako_DisableCollision_80051E54(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        z->scaleX = 0;
        z->flags.w |= 8;
    }

    if (z->monkeySignal == 1) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((AnimEntry *)z->animTable)[1].start;
        Zako_EnableCollision_80051DEC(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        Obj_PlaySE_80055424(z, 0x5C);
    }

    z->monkeySignal = 0;
    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        break;
    case 2:
        if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            z->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_8013E674(z);
            ZakoAI_Type19_StartColumnEffect_8013E6F8(z);
        }
        break;
    case 3:
        if (z->scaleX != 0) {
            z->scaleX--;
        } else {
            z->state = 4;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[3].start;
            ZakoAI_Type19_StopLoopSE_8013E6B4(z);
            Obj_PlaySE_80055424(z, 0x5E);
        }
        break;
    case 4:
        if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((AnimEntry *)z->animTable)[0].start;
            Zako_SetTypeModel_80052058(z, 0x19);
            Zako_DisableCollision_80051E54(z);
        }
        break;
    }
}
