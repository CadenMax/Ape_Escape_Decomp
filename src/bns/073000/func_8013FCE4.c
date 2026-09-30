#include "ctx.h"
#include "zako.h"

extern void func_8013FC30(Zako *arg0, s32 arg1);
extern void func_800573C0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_8013FCE4(Zako *arg0) {
    u8 temp;

    temp = arg0->type;
    if (temp == 0x67) {
        func_8013FC30(arg0, 0x68);
    } else if (temp == 0x68) {
        func_8013FC30(arg0, 0x69);
    }
    func_800573C0(arg0, 0, 0, 0);
}
