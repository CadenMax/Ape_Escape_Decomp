#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6A_NextChaseAnim_8013EB58(Zako *arg0) {
    switch (arg0->anim) {
    case 6:
        arg0->anim = 5;
        arg0->animFrame = arg0->animTable[10];
        break;
    case 5:
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
        break;
    case 1:
        arg0->anim = 2;
        arg0->animFrame = arg0->animTable[4];
        break;
    }
}
