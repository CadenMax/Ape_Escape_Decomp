#include "ctx.h"

extern s32 D_8013FBD8[16];

s32 *GalaxyMonkey_ClearGrid_80138974(void)
{
    s32 i;
    s32 *entry = D_8013FBD8;

    for (i = 0; i < 16; i++) {
        *entry++ = 0;
    }
    return entry;
}
