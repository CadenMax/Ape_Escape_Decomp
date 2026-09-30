#include "ctx.h"
#include "zako.h"

extern void func_800881F8(s32 arg0);

void func_8013F1B0(Zako *arg0) {
    s8 temp;

    temp = arg0->unk7C;
    if (temp != -1) {
        func_800881F8(temp);
    }
    arg0->unk7C = -1;
}
