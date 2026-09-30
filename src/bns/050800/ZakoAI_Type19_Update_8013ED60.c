#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type19_StartLoopSE_8013EC60(Zako *);
extern void ZakoAI_Type19_StopLoopSE_8013ECA0(Zako *);
extern void ZakoAI_Type19_StartColumnFX_8013ECE4(Zako *);

// // Woken by a monkey entering its node (unkCF == 1); runs a 300-frame effect column with a looping sound, then goes dormant again.
void ZakoAI_Type19_Update_8013ED60(Zako *arg0) {
    s32 state;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->radius = 0xFA;
        arg0->viewRadius = 0x200;
        arg0->loopSE = -1;
        arg0->state = 1;
        arg0->shadowSize = 0;
        arg0->anim = 0;
        arg0->flags.w &= ~0x1000;
        arg0->animFrame = ((AnimEntry *)arg0->animTable)->unk0;
        Zako_DisableCollision_80051E54(arg0);
        Zako_LoadModel_80052058(arg0, 0x84);
        arg0->scaleX = 0;
        arg0->flags.w |= 8;
    }
    if (arg0->monkeySignal == 1) {
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = ((AnimEntry *)arg0->animTable)[1].unk0;
        Zako_EnableCollision_80051DEC(arg0);
        Zako_LoadModel_80052058(arg0, 0x84);
        Obj_PlaySE_80055424(arg0, 0x5C);
    }
    arg0->monkeySignal = 0;
    func_80058154(arg0, arg0->radius);
    state = arg0->state;
    switch (state) {
    case 1:
        break;
    case 2:
        if (arg0->animFrame >= ((AnimEntry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = state;
            arg0->animFrame = ((AnimEntry *)arg0->animTable)[2].unk0;
            arg0->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_8013EC60(arg0);
            ZakoAI_Type19_StartColumnFX_8013ECE4(arg0);
        }
        break;
    case 3:
        if (arg0->scaleX != 0) {
            arg0->scaleX--;
        } else {
            arg0->state = 4;
            arg0->anim = state;
            arg0->animFrame = ((AnimEntry *)arg0->animTable)[3].unk0;
            ZakoAI_Type19_StopLoopSE_8013ECA0(arg0);
            Obj_PlaySE_80055424(arg0, 0x5E);
        }
        break;
    case 4:
        if (arg0->animFrame >= ((AnimEntry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = ((AnimEntry *)arg0->animTable)->unk0;
            Zako_LoadModel_80052058(arg0, 0x19);
            Zako_DisableCollision_80051E54(arg0);
        }
        break;
    }
}
