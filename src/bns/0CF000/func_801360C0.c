#include "ctx.h"

extern u32 D_801366D0[];
extern u32 D_801366D4[];
extern u32 D_80136714[];
extern u32 D_80136754[];

extern void func_801363A4(u32 *, u32);

u32 *func_801360C0(u32 *arg0) {
    u32 *dst;
    u32 *src;
    s32 i;

    dst = D_801366D4;
    src = arg0;
    i = 15;
    do {
        *dst++ = *src++;
    } while (--i != -1);

    dst = D_80136714;
    src = arg0 + 0x10;
    i = 15;
    do {
        *dst++ = *src++;
    } while (--i != -1);

    func_801363A4(D_801366D0, 0x20);
    func_801363A4(D_80136754, 0x20);
    return arg0;
}
