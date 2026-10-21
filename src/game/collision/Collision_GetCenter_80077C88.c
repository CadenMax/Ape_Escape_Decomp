#include "ctx.h"

extern s32 D_800EC310_playerStateFlags;

s32 Collision_GetCenter_80077C88(s16 type, u16 *src, u16 *dst) {
    if ((u16)(type - 6) < 4 || type == 0xC || type == 0xD || type == 0x10 || type == 0x11) {
        dst[0] = src[0];
        dst[1] = src[2];
        dst[2] = src[4];
    } else {
        dst[0] = src[0];
        dst[1] = src[2] - (s16)src[0x11] / 2;
        dst[2] = src[4];

        if (type == 1 && (D_800EC310_playerStateFlags & 0xF0) == 0x60) {
            dst[1] = src[2] + (s16)src[0x11] / 2;
        }
    }

    return 0;
}
