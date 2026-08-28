#include "ctx.h"

extern void *func_8008DE48(void *arg0, u16 *arg1);
extern void func_8008DAB0(u16 arg0, s32 arg1, s32 arg2);

void func_8008DEA8(void *arg0) {
    u16 sp10;

    while (1) {
        arg0 = func_8008DE48(arg0, &sp10);
        if (sp10 == 0) {
            break;
        }
        func_8008DAB0(sp10, 0x1F0, 0);
    }
}
