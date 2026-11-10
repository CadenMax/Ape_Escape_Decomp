// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80173DA0_crossVec
#define DECLARES_D_80173DB0_crossNormal
#define DECLARES_VectorNormal
#include "ctx.h"
#include "ski.h"

// A VECTOR (D_80173DA0_crossVec and D_80173DB0_crossNormal are VECTORs, as Ski_UpdateCamera_80117B94 declares them) with int
// members: the bytes need int, not VECTOR's long, in the products
typedef struct {
    s32 vx, vy, vz, pad;
} Vec;

// Declared as `Vec D_80173DA0_crossVec` (ski.h declares `VECTOR D_80173DA0_crossVec`): the shipped code in this file
// needs it.
extern Vec D_80173DA0_crossVec;

// Declared as `Vec D_80173DB0_crossNormal` (ski.h declares `VECTOR D_80173DB0_crossNormal`): the shipped code in this
// file needs it.
extern Vec D_80173DB0_crossNormal;

// Declared as returning void and taking v0 as Vec * and v1 as Vec * (Sony's declaration in libgte.h: s32
// VectorNormal(VECTOR *v0, VECTOR *v1)): the shipped code in this file needs it.
extern void VectorNormal(Vec *, Vec *);

// The course's terrain data: byte offsets of its height section and shade section.
typedef struct TerrainFile {
    s32 heightsOfs;
    s32 unk4;
    s32 shadesOfs;
} TerrainFile;

// The height section: the map's width and height, then one height byte per cell.
typedef struct TerrainHeights {
    u16 w;
    u16 h;
    u8 cells[1];
} TerrainHeights;

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void nrm(s32 ax, s32 az, s32 bx, s32 by, s32 bz, s32 ay) {
    D_80173DA0_crossVec.vx = ay * bz - az * by;
    D_80173DA0_crossVec.vy = az * bx - ax * bz;
    D_80173DA0_crossVec.vz = ax * by - ay * bx;
    while (ABS(D_80173DA0_crossVec.vx) > 0x4000 || ABS(D_80173DA0_crossVec.vy) > 0x4000 || ABS(D_80173DA0_crossVec.vz) > 0x4000) {
        D_80173DA0_crossVec.vx >>= 1;
        D_80173DA0_crossVec.vy >>= 1;
        D_80173DA0_crossVec.vz >>= 1;
    }

    if (D_80173DA0_crossVec.vx | D_80173DA0_crossVec.vy | D_80173DA0_crossVec.vz) {
        VectorNormal(&D_80173DA0_crossVec, &D_80173DB0_crossNormal);
    } else {
        D_80173DB0_crossNormal = D_80173DA0_crossVec;
    }
}

// Data other files use too (declared in their headers), defined in the file that owns it.
u8 D_801458C0_terrainShades[256][256];
s8 D_8015F240_heightMap[256][256];

void Ski_BuildTerrain_80119268(u8 *data, s32 unused, s16 flag) {
    Vec n[4];
    s16 ox;
    s16 oz;
    s16 w;
    s16 h;
    u8 *src;
    u8 *shade;
    TerrainHeights *hdr;
    s16 i;
    s16 j;
    s16 k;
    s16 l;
    s32 sum;
    s16 c;
    s16 x;
    s16 z;
    s32 hc;
    s32 st;
    s32 zi;

    src = ((TerrainHeights *)(data + ((TerrainFile *)data)->heightsOfs))->cells;

    if (flag) {
        shade = 0;
    } else {
        shade = data + ((TerrainFile *)data)->shadesOfs;
    }

    hdr = (TerrainHeights *)(data + ((TerrainFile *)data)->heightsOfs);
    w = hdr->w;
    h = hdr->h;
    ox = (0x100 - (s16)hdr->w) / 2;
    oz = (0x100 - (s16)hdr->h) / 2;

    for (i = 0; i < 256; i++) {
        for (j = 0; j < 256; j++) {
            D_8015F240_heightMap[i][j] = 0;
        }
    }

    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            D_8015F240_heightMap[oz + i][ox + j] = src[(h - 1 - i) * w + j] + 0x80;
        }
    }

    for (i = 0; i < 256; i += 8) {
        for (j = 0; j < 256; j += 8) {
            sum = 0;
            // do/while (0) in the increment: extra loop depth shifts register allocation for k/sum; needed for the byte match
            for (k = 0; k < 8; ({ do { k++; } while (0); })) {
                for (l = 0; l < 8; l++) {
                    sum += D_8015F240_heightMap[i + k][j + l] * 3;
                }
            }

            D_80140530_terrainBlockAvg[i / 8][j / 8] = sum / 64;
        }
    }

    for (i = 0; i < 256; i++) {
        for (j = 0; j < 256; j++) {
            nrm(0, -0x40, -0x40, D_8015F240_heightMap[i][(j - 1) & 0xFF] - D_8015F240_heightMap[i][j], 0, D_8015F240_heightMap[(i - 1) & 0xFF][j] - D_8015F240_heightMap[i][j]);
            n[0] = D_80173DB0_crossNormal;
            nrm(0x40, 0, 0, D_8015F240_heightMap[(i - 1) & 0xFF][j] - D_8015F240_heightMap[i][j], -0x40, D_8015F240_heightMap[i][(j + 1) & 0xFF] - D_8015F240_heightMap[i][j]);
            n[1] = D_80173DB0_crossNormal;
            nrm(0, 0x40, 0x40, D_8015F240_heightMap[i][(j + 1) & 0xFF] - D_8015F240_heightMap[i][j], 0, D_8015F240_heightMap[(i + 1) & 0xFF][j] - D_8015F240_heightMap[i][j]);
            n[3] = D_80173DB0_crossNormal;
            nrm(-0x40, 0, 0, D_8015F240_heightMap[(i + 1) & 0xFF][j] - D_8015F240_heightMap[i][j], 0x40, D_8015F240_heightMap[i][(j - 1) & 0xFF] - D_8015F240_heightMap[i][j]);
            n[2] = D_80173DB0_crossNormal;
            n[0].vx = (n[0].vx + n[1].vx + n[2].vx + n[3].vx) / 4;
            n[0].vy = (n[0].vy + n[1].vy + n[2].vy + n[3].vy) / 4;
            n[0].vz = (n[0].vz + n[1].vz + n[2].vz + n[3].vz) / 4;
            c = ((s16)(-(n[0].vx * -0x175 + n[0].vy * -0x250 + n[0].vz * -0x2EC) >> 12) - 0x100) / 12;
            if (c < 0) {
                c = 0;
            }

            if (c >= 0x40) {
                c = 0x3F;
            }

            x = j - ox;
            z = i - oz;

            if (shade == 0) {
                l = 0;
            } else {
                st = (w + 3) >> 2;

                if ((u16)x < w && (u16)z < h) {
                    zi = z + 1;
                    hc = (shade[(h - zi) * st + (x >> 2)] >> (6 - (x & 3) * 2)) & 3;
                } else {
                    hc = 0;
                }

                l = hc;
            }

            x = l;
            if (x != 0) {
                c -= c * x / 3;
            }

            D_801458C0_terrainShades[i][j] = c;
        }
    }
}
