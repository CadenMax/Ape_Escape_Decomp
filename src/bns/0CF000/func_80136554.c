#include "ctx.h"

extern u32 *D_801367F4;
extern char D_801366AC[];

extern void func_80136600(char *);

s32 func_80136554(u32 *arg0, u32 arg1) {
    volatile s32 timeout;

    timeout = 0x100000;
    while (*D_801367F4 & 0x1000000) {
        if (--timeout == -1) {
            func_80136600(D_801366AC);
            return -1;
        }
    }
    return 0;
}
