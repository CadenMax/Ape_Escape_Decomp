#include "ctx.h"
#include "zako.h"

extern s32 D_80143160_type4EPartHits;
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type4E_CheckPartHit_8013E768(Zako *z) {
    s32 ret;

    ret = 0;

    switch (D_80143160_type4EPartHits) {
    case 1:
        z->state = 5;
        z->anim = 2;
        z->animFrame = z->animTable[4];
        Obj_PlaySE_80055424(z, 0xB6);
        ret = 1;
        break;
    case 2:
        z->state = 5;
        z->anim = 3;
        z->animFrame = z->animTable[6];
        Obj_PlaySE_80055424(z, 0xB6);
        ret = 1;
        break;
    }

    return ret;
}
