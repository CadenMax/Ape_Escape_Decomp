#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410;

void func_8013D73C(Zako *arg0);
void func_8013D8A8(Zako *arg0);
void func_8013D840(Zako *arg0);

void func_8013EC44(Zako *arg0) {
    u8 temp;

    if (D_800EC410.frame & 1) {
        temp = arg0->life;
        if (temp < 5) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D8A8(arg0);
            func_8013D8A8(arg0);
            func_8013D840(arg0);
        } else if (temp < 0xA) {
            func_8013D73C(arg0);
            func_8013D73C(arg0);
            func_8013D840(arg0);
        } else if (temp < 0xF) {
            func_8013D73C(arg0);
        }
    }
}
