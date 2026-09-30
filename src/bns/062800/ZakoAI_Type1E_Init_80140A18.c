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

void ZakoAI_Type1E_Init_80140A18(Zako *arg0) {
    arg0->shadowSize = 0xFA;
    arg0->turnSpeed = 0x5B;
    arg0->life = 0x14;
    arg0->radius = 0xC8;
    arg0->viewRadius = 0x2BC;
    arg0->weight = 8;
    arg0->size = 0;
    arg0->flags.w = (arg0->flags.w & 0xFCFFFFFF) | 0x01000000;
    arg0->collFlags = -0x4000;
    arg0->flags.w = (arg0->flags.w & 0xFFFFEFFF) | 0x00200000;
    arg0->loopSE = -1;
    arg0->flags.w = arg0->flags.w | 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0x12, 0x135);
    arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 0x12, 0x12E);
    D_80145D20_type1EPhase = 0;
    D_80145D24_type1EPowerTimer = 0;
    D_80145D38_type1ECharged = 0;
    D_80145D28_type1EFlinch = 1;
    Zako_DisableCollision_80051E54(arg0);
    if (arg0->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    TrickCastle_InitFxSlots_8013D13C();
    arg0->unkDE = 0;
}
