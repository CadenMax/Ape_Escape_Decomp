#include "ctx.h"
#include "zako.h"

extern void func_8013E15C(Zako *);
extern void Obj_Countdown_800558AC(Zako *, int);
extern void func_8013DD64(Zako *);
extern void func_8005218C(Zako *);
extern void func_80051E54(Zako *);

void func_8013E17C(Zako *arg0) {
    func_8013E15C(arg0);
    arg0->state = 0xD;
    arg0->size = 0;
    Obj_Countdown_800558AC(arg0, 0x5A);
    func_8013DD64(arg0);
    func_8005218C(arg0);
    func_80051E54(arg0);
}
