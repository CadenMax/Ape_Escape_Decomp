#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type4E_CheckPartHit_8013E768(Zako *arg0) {
    s32 ret;

    ret = 0;
    switch (D_80143160_type4EPartHits) {
    case 1:
        arg0->state = 5;
        arg0->anim = 2;
        arg0->animFrame = arg0->animTable[4];
        Obj_PlaySE_80055424(arg0, 0xB6);
        ret = 1;
        break;
    case 2:
        arg0->state = 5;
        arg0->anim = 3;
        arg0->animFrame = arg0->animTable[6];
        Obj_PlaySE_80055424(arg0, 0xB6);
        ret = 1;
        break;
    }
    return ret;
}
