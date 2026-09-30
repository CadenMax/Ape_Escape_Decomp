#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type09_Slide_8013D2FC(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type09_Skid_8013D4B8(Zako *arg0) {
    if (!(arg0->flags.h[1] & 1)) {
        if (arg0->anim == 0x10) {
            ZakoAI_Type09_Slide_8013D2FC(arg0, -5, 0);
        } else {
            ZakoAI_Type09_Slide_8013D2FC(arg0, -0xA, 1);
        }
        Obj_ApplyVelocity_80055510(arg0);
    }
}
