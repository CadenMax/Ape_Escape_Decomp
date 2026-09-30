#include "ctx.h"
#include "zako.h"

extern u32 D_800EC410;
extern void func_8013D73C(Zako *arg0);
extern void func_8013D8A8(Zako *arg0);
extern void func_8013D840(Zako *arg0);

void func_8013F718(Zako *arg0) {
    u8 temp;

    if ((arg0->state != 0xD) && (D_800EC410 & 1)) {
        temp = arg0->life;
        if (temp < 5U) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0xAU) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0xFU) {
            func_8013D73C(arg0);
            func_8013D840(arg0);
            return;
        }
        if (temp < 0x14U) {
            func_8013D73C(arg0);
        }
    }
}
