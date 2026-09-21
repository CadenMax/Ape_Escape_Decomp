#include "ctx.h"

extern u32 *D_801367E0;
extern u32 *D_801367E4;
extern u32 *D_801367E8;
extern u32 *D_80136810;
extern u32 *D_80136818;

extern void func_801364C0(u32 *, u32);

void func_801363A4(u32 *arg0, u32 arg1) {
    func_801364C0(arg0, arg1);
    *D_80136818 |= 0x88;
    *D_801367E0 = (u32) (arg0 + 1);
    *D_801367E4 = ((arg1 >> 5) << 16) | 0x20;
    *D_80136810 = arg0[0];
    *D_801367E8 = 0x1000201;
}
