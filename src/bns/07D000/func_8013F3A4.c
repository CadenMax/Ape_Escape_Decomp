#include "ctx.h"
#include "zako.h"

extern u32 D_800EC410;

extern void func_8013F058(Zako *, s32);
extern void func_8013F240(Zako *, s32);
extern void func_8013F1C0(Zako *);

void func_8013F3A4(Zako *arg0) {
    u8 temp_v1;

    if ((arg0->state != 0x15) && (D_800EC410 & 1)) {
        temp_v1 = arg0->life;
        if (temp_v1 < 5U) {
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 0);
            func_8013F240(arg0, 1);
            func_8013F240(arg0, 0);
            func_8013F1C0(arg0);
            func_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xAU) {
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 0);
            func_8013F240(arg0, 1);
            func_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xFU) {
            func_8013F058(arg0, 1);
            func_8013F240(arg0, 1);
            return;
        }
        if (temp_v1 < 0x14U) {
            func_8013F058(arg0, 1);
        }
    }
}
