#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern s32 D_80143164_type4EAttackSide;
extern s32 D_80143168_type4EHitCooldown;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void ZakoAI_Type4E_ClearLeaves_8013DF48(void);
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type4E_DrawLeaves_8013E1E0(void);

// Spawns the two type-0x50 parts, sets attach points attach0/attach1 and registers the leaf draw hook.
void ZakoAI_Type4E_Init_8013E8A8(Zako *z) {
    z->shadowSize = 0x15E;
    z->radius = 0x12C;
    z->height = 0x30C;
    z->collFlags = -0x3F00;
    z->attack = 0;
    z->flags.w &= ~0x1000;
    z->life = 0x24;
    z->flags.w &= ~0x8000;
    z->loopSE = -1;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0xA, 0x78);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 9, 0x6F);
    Zako_SpawnType_80056BE4(0x50, 0, z->slot);
    Zako_SpawnType_80056BE4(0x50, 0, z->slot);
    D_80143164_type4EAttackSide = 0;
    D_80143160_type4EPartHits = 0;
    D_80143168_type4EHitCooldown = 0;
    z->unkA8 = 0;

    if (z->pathLen != 0) {
        Zako_FacePathPoint_8005868C(z, 1);
    }

    z->state = 1;
    z->anim = 4;
    z->animFrame = z->animTable[9] - 1;
    Zako_SetTypeModel_80052058(z, 0x78);
    ZakoAI_Type4E_ClearLeaves_8013DF48();
    Zako_AddFrameHook_800575A8(ZakoAI_Type4E_DrawLeaves_8013E1E0);
}
