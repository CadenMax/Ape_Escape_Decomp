#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern s32 D_80143164_type4EAttackSide;
extern s32 D_80143168_type4EHitCooldown;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void ZakoAI_Type4E_ClearChips_8013DF48(void);
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type4E_DrawChips_8013E1E0(void);

// Spawns the two type-0x50 parts, sets attach points unk74/unk78 and registers the chip draw hook.
void ZakoAI_Type4E_Init_8013E8A8(Zako *arg0) {
    arg0->shadowSize = 0x15E;
    arg0->radius = 0x12C;
    arg0->viewRadius = 0x30C;
    arg0->collFlags = -0x3F00;
    arg0->attack = 0;
    arg0->flags.w &= ~0x1000;
    arg0->life = 0x24;
    arg0->flags.w &= ~0x8000;
    arg0->loopSE = -1;
    arg0->flags.w |= 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0xA, 0x78);
    arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 9, 0x6F);
    Zako_SpawnType_80056BE4(0x50, 0, arg0->slot);
    Zako_SpawnType_80056BE4(0x50, 0, arg0->slot);
    D_80143164_type4EAttackSide = 0;
    D_80143160_type4EPartHits = 0;
    D_80143168_type4EHitCooldown = 0;
    arg0->unkA8 = 0;
    if (arg0->pathLen != 0) {
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    arg0->state = 1;
    arg0->anim = 4;
    arg0->animFrame = arg0->animTable[9] - 1;
    Zako_LoadModel_80052058(arg0, 0x78);
    ZakoAI_Type4E_ClearChips_8013DF48();
    Zako_AddFrameHook_800575A8(ZakoAI_Type4E_DrawChips_8013E1E0);
}
