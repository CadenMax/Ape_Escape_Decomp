#include "ctx.h"

extern s8 D_8015F240_heightMap[256][256];

s32 Ski_GetTerrainHeight_80117324(s16 arg0, s16 arg1) {
    s16 x;
    s16 y;
    s32 p00;
    s32 p10;
    s32 p01;
    s32 p11;
    s8 *p;

    x = (arg0 >> 7) + 0x80;
    y = (arg1 >> 7) + 0x80;
    if (((x & 0x7F) != 0x7F) && ((y & 0x7F) != 0x7F)) {
        p = &D_8015F240_heightMap[y & 0xFF][x & 0xFF];
        p00 = p[0] * 3;
        p10 = p[1] * 3;
        p01 = p[0x100] * 3;
        p11 = p[0x101] * 3;
    } else {
        p00 = D_8015F240_heightMap[y & 0xFF][x & 0xFF] * 3;
        p10 = D_8015F240_heightMap[y & 0xFF][(x + 1) & 0xFF] * 3;
        p01 = D_8015F240_heightMap[(y + 1) & 0xFF][x & 0xFF] * 3;
        p11 = D_8015F240_heightMap[(y + 1) & 0xFF][(x + 1) & 0xFF] * 3;
    }
    p00 = (p00 << 7) + (p10 - p00) * (arg0 & 0x7F);
    p01 = (p01 << 7) + (p11 - p01) * (arg0 & 0x7F);
    return ((p00 << 7) + (p01 - p00) * (arg1 & 0x7F)) >> 4;
}
