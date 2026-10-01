#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type19_StartLoopSE_8013E674(Zako *);
extern void ZakoAI_Type19_StartColumnFX_8013E6F8(Zako *);
extern void ZakoAI_Type19_StopLoopSE_8013E6B4(Zako *);

void ZakoAI_Type19_Update_8013E774(Zako *z) {
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 0xFA;
        z->viewRadius = 0x200;
        z->loopSE = -1;
        z->state = 1;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
        Zako_DisableCollision_80051E54(z);
        Zako_LoadModel_80052058(z, 0x84);
        z->scaleX = 0;
        z->flags.w |= 8;
    }
    if (z->monkeySignal == 1) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((AnimEntry *)z->animTable)[1].start;
        Zako_EnableCollision_80051DEC(z);
        Zako_LoadModel_80052058(z, 0x84);
        Obj_PlaySE_80055424(z, 0x5C);
    }
    z->monkeySignal = 0;
    func_80058154(z, z->radius);
    state = z->state;
    if (state == 2) {
        goto case2;
    }
    if (state <= 2) {
        goto done;
    }
    if (state == 3) {
        goto case3;
    }
    if (state == 4) {
        goto case4;
    }
    goto done;

case2:
    if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
        z->state = 3;
        z->anim = state;
        z->animFrame = ((AnimEntry *)z->animTable)[2].start;
        z->scaleX = 0x12C;
        ZakoAI_Type19_StartLoopSE_8013E674(z);
        ZakoAI_Type19_StartColumnFX_8013E6F8(z);
    }
    goto done;

case3:
    if (z->scaleX != 0) {
        z->scaleX--;
        goto done;
    }
    z->state = 4;
    z->anim = state;
    z->animFrame = ((AnimEntry *)z->animTable)[3].start;
    ZakoAI_Type19_StopLoopSE_8013E6B4(z);
    Obj_PlaySE_80055424(z, 0x5E);
    goto done;

case4:
    if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
        Zako_LoadModel_80052058(z, 0x19);
        Zako_DisableCollision_80051E54(z);
    }
done:
    ;
}
