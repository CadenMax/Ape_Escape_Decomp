#include "ctx.h"
#include "zako.h"

extern int ZakoAI_Type12_Sign_80141A20(int arg0);
extern void ZakoAI_Type12_EaseTilt_80141A40(s16 *arg0, int arg1);

// scaleX (0xC2) is reused here to hold last frame's unkA8, not a scale.
void ZakoAI_Type12_Tilt_80141A98(Zako *z) {
    z->rotX += ZakoAI_Type12_Sign_80141A20(z->unkA8 - z->scaleX) * 20;
    ZakoAI_Type12_EaseTilt_80141A40(&z->rotX, 0x17C);
    z->scaleX = z->unkA8;
}
