#include "ctx.h"

extern s32 D_800BF750[];
extern s32 D_800BF850;
extern s32 D_800DF858;

void Mem_Init_8008C0FC(void) {
    s32 *var_v0;
    s32 var_v1;
    char *base;

    var_v1 = 0x3F;
    base = (char *)D_800BF750;
    var_v0 = (s32 *)(base + 0xFC);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0--;
    } while (var_v1 >= 0);
    D_800BF850 = 0;
    D_800DF858 = 0x80102800;
}
