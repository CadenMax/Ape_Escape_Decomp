#include "ctx.h"

extern s32 D_800B8B70_trail;

void Trail_Clear_8001F8A4(void) {
    char *var_v0;
    s32 var_v1;

    D_800B8B70_trail = 0;
    var_v1 = 0xB;
    var_v0 = (char *)&D_800B8B70_trail;
    var_v0 += 0xDC;
    do {
        *(s32 *)(var_v0 + 0x14) = 0;
        var_v1 -= 1;
        var_v0 += -0x14;
    } while (var_v1 >= 0);
}
