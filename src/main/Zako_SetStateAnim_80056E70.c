#include "ctx.h"
#include "zako.h"

void Zako_SetStateAnim_80056E70(Zako *arg0, u8 arg1, u8 arg2) {
    u32 temp;
    u8 *tbl;

    temp = *((u8 *)arg0 + 0x7F);
    tbl = *(u8 *volatile *)&arg0->animTable;
    *(volatile u8 *)&arg0->state = arg1;
    *(volatile u8 *)&arg0->anim = arg2;
    *(volatile u8 *)&arg0->prevAnim = temp;
    temp = arg2;
    arg0->animFrame = *(u16 *)(tbl + temp * 4);
}
