#include "ctx.h"

void func_801236C8(s16, s16);

void func_801170C8(u8 *arg0, s16 arg1, s16 arg2) {
    if (!(*(u16 *)(arg0 + 0x34) & 0x100)) {
        func_801236C8(arg1, arg2);
    }
}
