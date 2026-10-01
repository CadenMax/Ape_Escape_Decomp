#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6C_ClearBeams_8013DC3C(void);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void ZakoAI_Type6C_InitBonePoints_8013E1C4(void);
extern void ZakoAI_Type6C_UpdateBeams_8013DCC8(void);
extern void Zako_AddFrameHook_800575A8(void *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type6C_Init_8013ECE8(Zako *z) {
    z->shadowSize = 0xC8;
    z->turnSpeed = 0x88;
    z->viewRadius = 0x280;
    z->radius = 0x12C;
    z->life = 0x14;
    z->drops = 9;
    z->size = 0;
    z->unk8F = 0;
    z->flags.w &= ~0x1000;
    z->loopSE = -1;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x1000000;
    Zako_WarpToPathPoint_80058658(z, 0);
    z->posY = z->posY + 0x2B8;
    ZakoAI_Type6C_InitBonePoints_8013E1C4();
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    ZakoAI_Type6C_ClearBeams_8013DC3C();
    Zako_AddFrameHook_800575A8(ZakoAI_Type6C_UpdateBeams_8013DCC8);
    Zako_DisableCollision_80051E54(z);
}
