#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void func_8014059C(Zako *);

s32 func_80140824(Zako *arg0) {
    u32 mode;

    Zako_TurnToPlayer_8005698C(arg0);
    mode = arg0->contact >> 0x1C;
    if (mode == 6) {
        arg0->state = (s8) mode;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        func_8014059C(arg0);
    } else {
        return 0;
    }
    return 1;
}
