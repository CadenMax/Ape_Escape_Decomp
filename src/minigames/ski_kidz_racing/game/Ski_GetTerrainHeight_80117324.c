#include "ctx.h"
#include "ski.h"

// The height map's side: 256 x 256 cells, so a cell's pointer + HEIGHTMAP_W is the cell one row down.
#define HEIGHTMAP_W 256

extern s8 D_8015F240_heightMap[HEIGHTMAP_W][HEIGHTMAP_W];

s32 Ski_GetTerrainHeight_80117324(s16 px, s16 pz) {
    s16 x;
    s16 y;
    s32 p00;
    s32 p10;
    s32 p01;
    s32 p11;
    s8 *p;

    x = (px >> 7) + 0x80;
    y = (pz >> 7) + 0x80;
    if (((x & 0x7F) != 0x7F) && ((y & 0x7F) != 0x7F)) {
        p = &D_8015F240_heightMap[y & 0xFF][x & 0xFF];
        p00 = p[0] * 3;
        p10 = p[1] * 3;
        p01 = p[HEIGHTMAP_W] * 3;
        p11 = p[HEIGHTMAP_W + 1] * 3;
    } else {
        p00 = D_8015F240_heightMap[y & 0xFF][x & 0xFF] * 3;
        p10 = D_8015F240_heightMap[y & 0xFF][(x + 1) & 0xFF] * 3;
        p01 = D_8015F240_heightMap[(y + 1) & 0xFF][x & 0xFF] * 3;
        p11 = D_8015F240_heightMap[(y + 1) & 0xFF][(x + 1) & 0xFF] * 3;
    }

    p00 = (p00 << 7) + (p10 - p00) * (px & 0x7F);
    p01 = (p01 << 7) + (p11 - p01) * (px & 0x7F);
    return ((p00 << 7) + (p01 - p00) * (pz & 0x7F)) >> 4;
}
