#include "ctx.h"
#include "zako.h"

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void TrickCastle_InitEffectSlots_8013D13C(void);
extern s32 D_80145D20_type1EPhase;
extern s32 D_80145D24_type1EPowerTimer;
extern s32 D_80145D28_type1EFlinch;
extern s32 D_80145D38_type1ECharged;

void ZakoAI_Type3C_Init_8013E930(Zako *z) {
    z->turnSpeed = 0x5B;
    z->life = 0x10;
    z->height = 0x2BC;
    z->shadowSize = 0xC8;
    z->size = 0xB;
    z->radius = 0xC8;
    z->weight = 8;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x01000000;
    z->drops = 6;
    z->flags.w = z->flags.w | 0x202000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0x12, 0xE7);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 0x12, 0xD2);
    z->collFlags = -0x4000;
    z->flags.w &= ~0x1000;
    z->pathIdx = 1;
    z->flags.w &= ~0x40;

    if (z->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
    }

    TrickCastle_InitEffectSlots_8013D13C();
    z->unkDE = 0;
    z->anim = 3;
    z->animFrame = z->animTable[6];
}
