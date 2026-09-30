#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80055738(Zako *, s16, s16, s16, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void func_80055BBC(Zako *, s32);
extern void func_80056400(Zako *, s32);

void func_8013F030(Zako *arg0) {
    s16 x;

    x = (u16)arg0->homeX + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12);
    if (func_80055738(arg0, x, (s16)arg0->posY,
                      (s16) ((u16)arg0->homeZ + ((func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12)),
                      0x14) != 0) {
        arg0->state = 1;
        Obj_Countdown_800558AC(arg0, 0x1E);
    }
    func_80055BBC(arg0, 8);
    func_80056400(arg0, 0x14);
}
