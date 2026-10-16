#include "ctx.h"
#include "zako.h"

extern void Effect_DrawTexturedSphere_8006E614(s32, s32, s32, s32);
extern void Zako_AddGrabHitSphere_80058344(Zako *, s32, s32);

void ZakoAI_Type3F_GrabHitSphere_8013F80C(Zako *z) {
    s32 attach;

    attach = z->attach0;
    Effect_DrawTexturedSphere_8006E614(attach, 0xC8, 4, 0x645050);
    Zako_AddGrabHitSphere_80058344(z, attach, 0xC8);
}
