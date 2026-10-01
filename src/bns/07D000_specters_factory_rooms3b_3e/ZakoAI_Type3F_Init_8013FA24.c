#include "ctx.h"
#include "zako.h"


extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type3F_LoadShotModel_8013F9F4(Zako *);
extern s32 D_80142000_hitSphereCooldown;

void ZakoAI_Type3F_Init_8013FA24(Zako *z) {
    s32 t;

    z->shadowSize = 0xC8;
    z->turnSpeed = 0x5B;
    z->life = 0x14;
    z->radius = 0xC8;
    z->weight = 0xA;
    z->viewRadius = 0x2BC;
    z->attack = 0x800;
    z->collFlags = -0x3EFF;
    z->hitAnim = 1;
    z->flags.w |= 0x200000;
    z->drops = 6;
    z->flags.bits.b24 = 1;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0x16, 0x14E);
    z->searchRadius = 0x320;
    z->loopSE = -1;
    z->pathIdx = 1;
    D_80142000_hitSphereCooldown = 0;
    z->flags.w &= ~0x40;
    t = z->pathLen;
    z->flags.w &= ~0x1000;
    if (t != 0) {
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
    }
    ZakoAI_Type3F_LoadShotModel_8013F9F4(z);
}
