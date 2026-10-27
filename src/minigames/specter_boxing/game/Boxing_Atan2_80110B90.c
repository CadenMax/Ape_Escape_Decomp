#include "ctx.h"
#include "boxing.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u16 D_8012DB10_atanTable[];

s16 Boxing_Atan2_80110B90(s16 x, s16 y) {
    int ny;

    if (x >= 0) {
        if (y >= 0) {
            if (x >= y) {
                if ((x | y) == 0) {
                    return 0;
                }

                return 0x400 - D_8012DB10_atanTable[(y << 10) / x];
            }

            return D_8012DB10_atanTable[(x << 10) / y];
        }

        ny = -y;
        if (x >= ny) {
            return D_8012DB10_atanTable[(ny << 10) / x] + 0x400;
        }

        return 0x800 - D_8012DB10_atanTable[(x << 10) / ny];
    }

    if (y >= 0) {
        if (-x >= y) {
            return D_8012DB10_atanTable[(y << 10) / -x] + 0xC00;
        }

        return (0x1000 - D_8012DB10_atanTable[((-x) << 10) / y]) & 0xFFF;
    }

    if (-x >= -y) {
        return 0xC00 - D_8012DB10_atanTable[((-y) << 10) / -x];
    }

    return D_8012DB10_atanTable[((-x) << 10) / -y] + 0x800;
}
