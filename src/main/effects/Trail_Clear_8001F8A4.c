#include "ctx.h"

extern s32 D_800B8B70_trail;

void Trail_Clear_8001F8A4(void) {
    char *p;
    s32 i;

    D_800B8B70_trail = 0;
    i = 0xB;
    p = (char *)&D_800B8B70_trail;
    p += 0xDC;
    do {
        *(s32 *)(p + 0x14) = 0;
        i -= 1;
        p += -0x14;
    } while (i >= 0);
}
