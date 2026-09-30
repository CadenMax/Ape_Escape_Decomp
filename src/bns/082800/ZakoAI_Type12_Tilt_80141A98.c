#include "ctx.h"
#include "zako.h"

extern int ZakoAI_Type12_Sign_80141A20(int arg0);
extern void ZakoAI_Type12_EaseTilt_80141A40(s16 *arg0, int arg1);

void ZakoAI_Type12_Tilt_80141A98(Zako *arg0) {
    arg0->rotX += ZakoAI_Type12_Sign_80141A20(arg0->unkA8 - arg0->scaleX) * 20;
    ZakoAI_Type12_EaseTilt_80141A40(&arg0->rotX, 0x17C);
    arg0->scaleX = arg0->unkA8;
}
