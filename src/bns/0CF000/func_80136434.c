#include "ctx.h"

extern u32 *D_801367EC;
extern u32 *D_801367F0;
extern u32 *D_801367F4;
extern u32 *D_80136818;

extern void func_80136554(u32 *, u32);

void func_80136434(u32 *arg0, u32 arg1) {
    func_80136554(arg0, arg1);
    *D_80136818 |= 0x88;
    *D_801367F4 = 0;
    *D_801367EC = (u32) arg0;
    *D_801367F0 = ((arg1 >> 5) << 16) | 0x20;
    *D_801367F4 = 0x1000200;
}
