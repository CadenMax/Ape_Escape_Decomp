#include "ctx.h"

extern u32 *D_80136814;
extern char D_8013669C[];

extern void func_80136600(char *);

s32 func_801364C0(u32 *arg0, u32 arg1) {
    volatile s32 timeout;

    timeout = 0x100000;
    while (*D_80136814 & 0x20000000) {
        if (--timeout == -1) {
            func_80136600(D_8013669C);
            return -1;
        }
    }
    return 0;
}
