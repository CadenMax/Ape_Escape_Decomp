#include "ctx.h"
#include "zako.h"

extern int func_800721D0(int);
extern void Zako_ApplyKnockback_8005242C(Zako *, int);
extern void Sound_PlaySE_800878D0(int);

void func_8013EB8C(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        Zako_ApplyKnockback_8005242C(arg0, func_800721D0(*(u16 *)&arg0->contact & 0xFFF));
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
    }
}
