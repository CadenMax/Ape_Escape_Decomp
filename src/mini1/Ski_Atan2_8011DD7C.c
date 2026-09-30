#include "ctx.h"

extern u16 D_80138828[];

s16 Ski_Atan2_8011DD7C(s32 x, s32 y) {
    if (x >= 0) {
        if (y >= 0) {
            if (x >= y) {
                if ((x | y) == 0) {
                    return 0;
                }
                return D_80138828[(y << 10) / x] + 0x400;
            }
            return 0x800 - D_80138828[(x << 10) / y];
        }
        y = -y;
        if (x >= y) {
            return 0x400 - D_80138828[(y << 10) / x];
        }
        return D_80138828[(x << 10) / y];
    }
    if (y >= 0) {
        x = -x;
        if (x >= y) {
            return 0xC00 - D_80138828[(y << 10) / x];
        }
        return D_80138828[(x << 10) / y] + 0x800;
    }
    x = -x;
    y = -y;
    if (x >= y) {
        return D_80138828[(y << 10) / x] + 0xC00;
    }
    return (0x1000 - D_80138828[(x << 10) / y]) & 0xFFF;
}
