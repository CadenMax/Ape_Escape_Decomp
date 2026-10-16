#include "ctx.h"
#include "roomobj.h"

s32 Mechanism_Boss2EventInit_80145670(Mechanism *e) {
    e->unk6 = 0;
    e->state = (u16)e->unk8;
    return 0;
}
