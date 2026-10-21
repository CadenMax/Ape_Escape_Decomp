#include "ctx.h"
#include "zako.h"

extern s32 D_80145D28_type1EFlinch;

void ZakoAI_Type1E_OnDamage_801402D8(Zako *e, s32 idx) {
    u32 temp;
    s32 flag;

    temp = e->flags.w;
    if ((temp >> 0x14) & 1) {
        e->flags.w = temp & 0xFFEFFFFF;

        if (e->life != 0) {
            e->state = 9;
            e->anim = 1;
            flag = 1;
            e->animFrame = e->animTable[2];
            D_80145D28_type1EFlinch = flag;
            return;
        }

        e->state = 4;
        e->anim = 4;
        e->animFrame = e->animTable[8];
    }
}
