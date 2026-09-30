#include "ctx.h"
#include "zako.h"

void Zako_SetStateAnim_80056E70(Zako *z, u8 state, u8 anim) {
    u32 temp;
    u8 *tbl;

    temp = *((u8 *)z + 0x7F);
    tbl = *(u8 *volatile *)&z->animTable;
    *(volatile u8 *)&z->state = state;
    *(volatile u8 *)&z->anim = anim;
    *(volatile u8 *)&z->prevAnim = temp;
    temp = anim;
    z->animFrame = *(u16 *)(tbl + temp * 4);
}
