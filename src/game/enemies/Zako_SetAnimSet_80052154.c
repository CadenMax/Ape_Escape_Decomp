#include "ctx.h"
#include "zako.h"

extern s32 *Zako_GetAnimTable_800520C8(Zako *, s32);

void Zako_SetAnimSet_80052154(Zako *z, s32 type) {
    s32 *anims;

    anims = Zako_GetAnimTable_800520C8(z, type);
    if (anims != 0) {
        z->animTable = (u16 *)anims;
        z->animFrame = 0;
        z->anim = 0;
    }
}
