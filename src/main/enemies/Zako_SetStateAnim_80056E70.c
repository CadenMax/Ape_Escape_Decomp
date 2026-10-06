#include "ctx.h"
#include "zako.h"

void Zako_SetStateAnim_80056E70(Zako *z, u8 state, u8 anim) {
    u32 temp;
    u16 *tbl;

    temp = z->anim;
    tbl = z->animTable;
    z->state = state;
    z->anim = anim;
    z->prevAnim = temp;
    temp = anim;
    z->animFrame = tbl[temp * 2];
}
