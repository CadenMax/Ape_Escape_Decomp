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

void ZakoAI_Type1E_Init_80140A18(Zako *z) {
    z->shadowSize = 0xFA;
    z->turnSpeed = 0x5B;
    z->life = 0x14;
    z->radius = 0xC8;
    z->height = 0x2BC;
    z->weight = 8;
    z->size = 0;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x01000000;
    z->collFlags = -0x4000;
    z->flags.w = (z->flags.w & 0xFFFFEFFF) | 0x00200000;
    z->loopSE = -1;
    z->flags.w = z->flags.w | 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0x12, 0x135);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 0x12, 0x12E);
    D_80145D20_type1EPhase = 0;
    D_80145D24_type1EPowerTimer = 0;
    D_80145D38_type1ECharged = 0;
    D_80145D28_type1EFlinch = 1;
    Zako_DisableCollision_80051E54(z);

    if (z->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
    }

    z->anim = 0;
    z->animFrame = *z->animTable;
    TrickCastle_InitEffectSlots_8013D13C();
    z->unkDE = 0;
}
