#include "ctx.h"
#include "zako.h"

extern void func_8006E614(s32, s32, s32, s32);
extern void Zako_AddGrabHitSphere_80058344(Zako *, s32, s32);

void ZakoAI_Type3F_GrabHitSphere_8013F80C(Zako *arg0) {
    s32 temp_s0;

    temp_s0 = arg0->attach0;
    func_8006E614(temp_s0, 0xC8, 4, 0x645050);
    Zako_AddGrabHitSphere_80058344(arg0, temp_s0, 0xC8);
}
