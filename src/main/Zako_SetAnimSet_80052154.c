#include "ctx.h"
#include "zako.h"

extern s32 *Zako_LoadAnims_800520C8(Zako *, s32);

void Zako_SetAnimSet_80052154(Zako *arg0, s32 arg1) {
    s32 *temp_v0;

    temp_v0 = Zako_LoadAnims_800520C8(arg0, arg1);
    if (temp_v0 != 0) {
        arg0->animTable = (u16 *)temp_v0;
        arg0->animFrame = 0;
        arg0->anim = 0;
    }
}
