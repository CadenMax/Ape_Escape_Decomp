#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

int ZakoAI_Type1E_CheckStun_801401F8(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 6) {
        arg0->state = 8;
        arg0->anim = 0xA;
        arg0->animFrame = arg0->animTable[0x14];
        Obj_PlaySE_80055424(arg0, 0xB5);
    }
}
