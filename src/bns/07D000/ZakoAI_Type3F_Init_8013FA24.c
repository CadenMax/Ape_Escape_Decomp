#include "ctx.h"
#include "zako.h"


extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type3F_LoadShotModel_8013F9F4(Zako *);
extern s32 D_80142000_hitSphereCooldown;

void ZakoAI_Type3F_Init_8013FA24(Zako *arg0) {
    s32 t;

    arg0->shadowSize = 0xC8;
    arg0->turnSpeed = 0x5B;
    arg0->life = 0x14;
    arg0->radius = 0xC8;
    arg0->weight = 0xA;
    arg0->viewRadius = 0x2BC;
    arg0->attack = 0x800;
    arg0->collFlags = -0x3EFF;
    arg0->hitAnim = 1;
    arg0->flags.w |= 0x200000;
    arg0->drops = 6;
    arg0->flags.bits.b24 = 1;
    arg0->flags.w |= 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0x16, 0x14E);
    arg0->searchRadius = 0x320;
    arg0->loopSE = -1;
    arg0->pathIdx = 1;
    D_80142000_hitSphereCooldown = 0;
    arg0->flags.w &= ~0x40;
    t = arg0->pathLen;
    arg0->flags.w &= ~0x1000;
    if (t != 0) {
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    ZakoAI_Type3F_LoadShotModel_8013F9F4(arg0);
}
