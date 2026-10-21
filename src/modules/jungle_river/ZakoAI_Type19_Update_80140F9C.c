#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type19_StartLoopSE_80140E9C(Zako *);
extern void ZakoAI_Type19_StopLoopSE_80140EDC(Zako *);
extern void ZakoAI_Type19_StartLightColumn_80140F20(Zako *);

// ZAKO type 0x19 (level 4): collision off until a monkey signal (monkeySignal == 1); then plays anim 1 (SE 0x5C), starts a light column and loop SE 0x705D, holds while scaleX counts down from 0x12C (300), then retracts (SE 0x5E) and goes back to model 0x19 with collision off.
void ZakoAI_Type19_Update_80140F9C(Zako *p) {
    s32 state;

    if (!((p->flags.w >> 3) & 1)) {
        p->radius = 0xFA;
        p->height = 0x200;
        p->loopSE = -1;
        p->state = 1;
        p->shadowSize = 0;
        p->anim = 0;
        p->flags.w = p->flags.w & ~0x1000;
        p->animFrame = ((AnimEntry *)p->animTable)[0].start;
        Zako_DisableCollision_80051E54(p);
        Zako_SetTypeModel_80052058(p, 0x84);
        p->scaleX = 0;
        p->flags.w = p->flags.w | 8;
    }

    if (p->monkeySignal == 1) {
        p->state = 2;
        p->anim = 1;
        p->animFrame = ((AnimEntry *)p->animTable)[1].start;
        Zako_EnableCollision_80051DEC(p);
        Zako_SetTypeModel_80052058(p, 0x84);
        Obj_PlaySE_80055424(p, 0x5C);
    }

    p->monkeySignal = 0;
    Zako_EmptyStub_80058154(p, p->radius);
    state = p->state;
    switch (state) {
    case 1:
        break;
    case 2:
        if (p->animFrame >= ((AnimEntry *)p->animTable)[p->anim].end) {
            p->state = 3;
            p->anim = state;
            p->animFrame = ((AnimEntry *)p->animTable)[2].start;
            p->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_80140E9C(p);
            ZakoAI_Type19_StartLightColumn_80140F20(p);
        }
        break;
    case 3:
        if (p->scaleX != 0) {
            p->scaleX = p->scaleX - 1;
        } else {
            p->state = 4;
            p->anim = state;
            p->animFrame = ((AnimEntry *)p->animTable)[3].start;
            ZakoAI_Type19_StopLoopSE_80140EDC(p);
            Obj_PlaySE_80055424(p, 0x5E);
        }
        break;
    case 4:
        if (p->animFrame >= ((AnimEntry *)p->animTable)[p->anim].end) {
            p->state = 1;
            p->anim = 0;
            p->animFrame = ((AnimEntry *)p->animTable)[0].start;
            Zako_SetTypeModel_80052058(p, 0x19);
            Zako_DisableCollision_80051E54(p);
        }
        break;
    }
}
