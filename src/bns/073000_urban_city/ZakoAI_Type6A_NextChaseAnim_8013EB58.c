#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6A_NextChaseAnim_8013EB58(Zako *z) {
    switch (z->anim) {
    case 6:
        z->anim = 5;
        z->animFrame = z->animTable[10];
        break;
    case 5:
        z->anim = 1;
        z->animFrame = z->animTable[2];
        break;
    case 1:
        z->anim = 2;
        z->animFrame = z->animTable[4];
        break;
    }
}
