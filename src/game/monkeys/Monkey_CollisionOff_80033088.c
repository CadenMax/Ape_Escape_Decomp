#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

s32 Monkey_CollisionOff_80033088(void) {
    Monkey *sp;
    u32 flags;
    s32 ret;

    sp = D_800B4DC8_curMonkey;
    flags = sp->flags2;
    if (((flags >> 1) & 1) == 0) {
        ret = 0;
    } else {
        sp->flags2 = flags & ~2;
        Collision_Remove_80072078(&sp->posX);
        Target_Remove_8007CE24(sp->rootTrans);
        ret = 1;
    }

    return ret;
}
