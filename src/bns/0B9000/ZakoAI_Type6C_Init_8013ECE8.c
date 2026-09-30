#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6C_ClearBeams_8013DC3C(void);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void ZakoAI_Type6C_InitBonePoints_8013E1C4(void);
extern void ZakoAI_Type6C_UpdateBeams_8013DCC8(void);
extern void Zako_AddFrameHook_800575A8(void *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type6C_Init_8013ECE8(Zako *arg0) {
    arg0->shadowSize = 0xC8;
    arg0->turnSpeed = 0x88;
    arg0->viewRadius = 0x280;
    arg0->radius = 0x12C;
    arg0->life = 0x14;
    arg0->drops = 9;
    arg0->size = 0;
    arg0->unk8F = 0;
    arg0->flags.w &= ~0x1000;
    arg0->loopSE = -1;
    arg0->flags.w = (arg0->flags.w & 0xFCFFFFFF) | 0x1000000;
    Zako_WarpToPathPoint_80058658(arg0, 0);
    arg0->posY = arg0->posY + 0x2B8;
    ZakoAI_Type6C_InitBonePoints_8013E1C4();
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    ZakoAI_Type6C_ClearBeams_8013DC3C();
    Zako_AddFrameHook_800575A8(ZakoAI_Type6C_UpdateBeams_8013DCC8);
    Zako_DisableCollision_80051E54(arg0);
}
