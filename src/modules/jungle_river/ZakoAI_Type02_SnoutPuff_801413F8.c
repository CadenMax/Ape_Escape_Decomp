#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type02_PlaySENear_801413AC(Zako *, s32);

void ZakoAI_Type02_SnoutPuff_801413F8(Zako *z) {
    s16 dirX;
    s16 dirZ;
    s32 fwdX;
    s32 fwdZ;
    s32 sideX;
    s32 sideZ;
    u16 base;
    u16 frame;

    dirX = z->dir.vx;
    dirZ = z->dir.vz;
    fwdX = (dirX * 0x7D) >> 0xC;
    fwdZ = (dirZ * 0x7D) >> 0xC;
    sideX = ((-dirZ) * 0x19) >> 0xC;
    sideZ = (dirX * 0x19) >> 0xC;
    base = z->animTable[z->anim * 2];
    frame = z->animFrame;
    if ((frame != base + 0xA) && (frame != base + 0x11)) {
        return;
    }

    Zako_SpawnEffect_80057524(z, 4, fwdX + sideX, 0x64, fwdZ + sideZ);
    Zako_SpawnEffect_80057524(z, 4, fwdX - sideX, 0x64, fwdZ - sideZ);
    ZakoAI_Type02_PlaySENear_801413AC(z, 0xBA);
}
