#include "ctx.h"
#include "zako.h"

void func_80053CD4(Zako *arg0) {
    u16 temp;
    arg0->state = 3;
    arg0->anim = 2;
    temp = arg0->animTable[5];
    arg0->turnStep = 0;
    arg0->unkA8 = 0;
    arg0->unk8F = 0;
    arg0->unkAA = 0;
    arg0->animFrame = temp - 1;
}
