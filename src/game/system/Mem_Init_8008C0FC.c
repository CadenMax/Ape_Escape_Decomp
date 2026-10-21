#include "ctx.h"

extern s32 D_800BF750_smallocOwners[];
extern s32 D_800BF850_smallocStart;
extern s32 D_800DF858_bumpPtr;

void Mem_Init_8008C0FC(void) {
    s32 *p;
    s32 i;
    char *base;

    i = 0x3F;
    base = (char *)D_800BF750_smallocOwners;
    p = (s32 *)(base + 0xFC);
    do {
        *p = 0;
        i -= 1;
        p--;
    } while (i >= 0);

    D_800BF850_smallocStart = 0;
    D_800DF858_bumpPtr = 0x80102800;
}
