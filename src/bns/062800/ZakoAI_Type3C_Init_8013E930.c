#include "ctx.h"
#include "zako.h"

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void TrickCastle_InitFxSlots_8013D13C(void);
extern s32 D_80145D20_type1EPhase;
extern s32 D_80145D24_type1EPowerTimer;
extern s32 D_80145D28_type1EFlinch;
extern s32 D_80145D38_type1ECharged;

void ZakoAI_Type3C_Init_8013E930(Zako *arg0) {
    arg0->turnSpeed = 0x5B;
    arg0->life = 0x10;
    arg0->viewRadius = 0x2BC;
    arg0->shadowSize = 0xC8;
    arg0->size = 0xB;
    arg0->radius = 0xC8;
    arg0->weight = 8;
    arg0->flags.w = (arg0->flags.w & 0xFCFFFFFF) | 0x01000000;
    arg0->drops = 6;
    arg0->flags.w = arg0->flags.w | 0x202000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0x12, 0xE7);
    arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 0x12, 0xD2);
    arg0->collFlags = -0x4000;
    arg0->flags.w &= ~0x1000;
    arg0->pathIdx = 1;
    arg0->flags.w &= ~0x40;
    if (arg0->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    TrickCastle_InitFxSlots_8013D13C();
    arg0->unkDE = 0;
    arg0->anim = 3;
    arg0->animFrame = arg0->animTable[6];
}
