#include "ctx.h"

extern u16 D_800AE9D0;
extern void func_80055424(s32, s32);

void func_8013D6EC(s32 arg0) {
    u16 temp;

    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 7) == 0) {
        func_80055424(arg0, 0xB1);
    }
}
