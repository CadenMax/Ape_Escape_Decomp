#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Target_Add_8007CDE8(void *);

s32 Monkey_CollisionOn_80033028(void) {
    Monkey *sp;
    u32 flags;
    s32 ret;

    sp = D_800B4DC8_curMonkey;
    flags = sp->flags2;
    if ((flags >> 1) & 1) {
        ret = 0;
    } else {
        sp->flags2 = flags | 2;
        Collision_Set_80071EA4(3, &sp->posX, sp);
        Target_Add_8007CDE8(sp->rootTrans);
        ret = 1;
    }

    return ret;
}
