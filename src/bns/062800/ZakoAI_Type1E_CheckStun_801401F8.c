#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

int ZakoAI_Type1E_CheckStun_801401F8(Zako *z) {
    if ((z->contact >> 0x1C) == 6) {
        z->state = 8;
        z->anim = 0xA;
        z->animFrame = z->animTable[0x14];
        Obj_PlaySE_80055424(z, 0xB5);
    }
}
