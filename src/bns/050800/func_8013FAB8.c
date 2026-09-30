#include "ctx.h"
#include "zako.h"

extern s32 func_8013FA40(s32);
extern void func_8013FA60(s16 *, s32);

void func_8013FAB8(Zako *actor) {
    actor->rotX += func_8013FA40(actor->posX - actor->unkBC) * 10;
    actor->rotZ += func_8013FA40(actor->posZ - actor->unkC0) * 10;
    func_8013FA60(&actor->rotX, 0x17C);
    func_8013FA60(&actor->rotZ, 0x17C);
    actor->unkBC = actor->posX;
    actor->unkC0 = actor->posZ;
}
