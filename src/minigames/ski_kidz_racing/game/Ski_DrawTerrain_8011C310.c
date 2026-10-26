#include "ctx.h"
#include "sprt.h"
#include "libgpu.h"
#include "ski.h"

extern u16 D_801403F8_raceFlags;
extern s16 D_8014039E_geomScreen;
extern s16 D_801403D0_bufIdx;
extern u32 *D_801403A4_curOt;
extern s32 D_80140358_camX;
extern s32 D_80140360_camZ;
extern s32 D_80140398_terrainPrimIdx;
extern u32 *D_80140388_terrainPrims;
extern u32 *D_801403FC_terrainPrimBufs;
extern s16 D_80140460_modelPrimWords;
extern u8 *D_80140464_modelPrimCursor;
extern s16 D_80140410_viewWidth;
extern s16 D_80140412_geomOffsetX;
extern s16 D_80140414_geomOffsetY;
extern SkiSkyPanel D_80177F00_skyPanels[];
extern MATRIX D_80142C08_viewMatrix;
extern u16 D_80140530_terrainBlockAvg[32][32];
extern u8 D_80173E00_cellShapePrimBufs[];

extern void AddPrim(u32 *, void *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void ApplyRotMatrix(SVECTOR *, VECTOR *);
extern void RotTrans(SVECTOR *, VECTOR *, s32 *);
extern void Ski_DrawCellShape_8011A454(s32, s32);
extern void Ski_DrawTerrainLod0_8010A3F8(s16, s16, s16, s16, s16, s16);
extern void Ski_DrawTerrainLod1_8010BBA8(s16, s16);
extern void Ski_DrawTerrainLod3_8010BFC0(s16, s16, s16, s16, s16, s16);
extern void Ski_DrawTerrainLod4_8010C6D0(s16, s16);

// One frame's terrain packet buffer, in words (Ski_InitSky_80119E10 allocates two: 0xA900 bytes). The packets
// are written from the end down (D_80140398_terrainPrimIdx); split screen gives each view half.
#define TERRAIN_BUF_WORDS 0x1520

// Split screen: the second view's model packets start this far into the frame's 0x2000-byte buffer.
#define MODEL_PRIM_VIEW_BYTES 0x1000

#define ABS(x) abs(x)
extern int abs(int);
#define GRID(v) ((((v) / 1024 >> 7) - 0x24) & ~7)

void Ski_DrawTerrain_8011C310(s32 unused, s16 view) {
    SVECTOR sv;
    s32 flag[2];
    u16 grid[9][9];
    VECTOR d;
    VECTOR o;
    s16 i;
    s16 j;
    s16 span;
    s16 ang;
    u32 *ot;
    s16 hi;
    s16 lo;
    SkiSkyPanel *pn;
    s16 a;
    s16 b;
    s16 c;
    s32 e;
    s32 top;
    s16 ht;
    s16 y0;
    s16 y1;
    s16 dv;
    s16 v0t;
    s16 yt;
    s16 v1b;
    s16 yb;
    s16 an;
    POLY_FT4 *ft;
    s16 q0;
    s16 q1;
    s16 dq;
    s16 u0l;
    s16 xl;
    s16 u1r;
    s16 xr;
    u32 *pp;
    s16 m;
    s16 tm;
    s32 lo2;
    s32 hi2;
    s32 mid1;
    s32 mid2;
    u16 *g;
    u32 col;
    u32 t;
    u16 *row;
    s16 k;
    s32 q;
    s16 base;
    s16 alt;
    s32 x;
    s32 y;
    u16 *up;
    u16 *dn;
    s32 h;
    u16 hh;

    if (!(D_801403F8_raceFlags & 0x400)) {
        lo = -0x260;
        hi = 0xA0;
    } else {
        lo = -0x280;
        hi = 0x80;
    }

    pn = &D_80177F00_skyPanels[view * 2 + D_801403D0_bufIdx];
    ot = D_801403A4_curOt;
    a = Ski_Atan2_8011DD7C(0xA0, -D_8014039E_geomScreen);
    b = Ski_Atan2_8011DD7C(0x80, -D_8014039E_geomScreen);
    b = b * 4;
    c = -Ski_Atan2_8011DD7C(D_80142C08_viewMatrix.m[2][0], D_80142C08_viewMatrix.m[2][2]);
    e = D_80142C08_viewMatrix.m[2][1] * 3 >> 3;
    top = (e - b) >> 1;
    ht = ((e + b) >> 1) - top;
    y0 = ((lo - top) << 8) / ht;
    y1 = ((hi - top) << 8) / ht;
    ang = ((c - a) >> 1) & 0x7FF;
    span = ((((c + a) >> 1) - ang + 0x400) & 0x7FF) - 0x400;

    if (y0 < 0x100 && y1 >= 0) {
        dv = ((hi - lo) << 8) / ht;

        if (y0 < 0) {
            v0t = (-y0 << 8) / dv;
            yt = y0 + v0t * dv / 256;
        } else {
            yt = y0;
            v0t = 0;
        }

        if (y1 > 0x100) {
            v1b = ((0x100 - y0) << 8) / dv;
            if (v1b >= 0x100) {
                v1b = 0xFF;
            }

            yb = yt + (v1b - v0t) * dv / 256;
        } else {
            yb = y1;
            v1b = 0xFF;
        }

        ft = pn->ft;
        an = ang & 0x700;

        while (1) {
            q0 = ((((an - ang) + 0x400) & 0x7FF) - 0x400) * 0x140 / span;
            q1 = (((((s16)(an + 0x100) - ang) + 0x400) & 0x7FF) - 0x400) * 0x140 / span;
            dq = 0x14000 / span;

            if (q0 < 0) {
                u0l = (-q0 << 8) / dq;
                xl = q0 + u0l * dq / 256;
            } else {
                xl = q0;
                u0l = 0;
            }

            if (q1 > 0x140) {
                u1r = ((0x140 - q0) << 8) / dq + 1;
                if (u1r >= 0x100) {
                    u1r = 0xFF;
                }

                xr = xl + (u1r - u0l) * dq / 256;
            } else {
                u1r = 0xFF;
                xr = q1;
            }

            ft->x2 = xl;
            ft->x0 = xl;
            ft->x3 = xr;
            ft->x1 = xr;
            ft->y1 = yt;
            ft->y0 = yt;
            ft->y3 = yb;
            ft->y2 = yb;
            ft->u2 = u0l;
            ft->u0 = u0l;
            ft->u3 = u1r;
            ft->u1 = u1r;
            ft->v1 = v0t;
            ft->v0 = v0t;
            ft->v3 = v1b;
            ft->v2 = v1b;
            AddPrim(ot, ft);
            an += 0x100;

            if (q1 > 0x140) {
                break;
            }

            ft++;
        }
    }

    if (y0 > 0) {
        if (y0 > 0x100) {
            y0 = 0x100;
        }

        pn->t0.y0 = 0;
        pn->t0.h = y0;
        AddPrim(ot, &pn->t0);
    }

    if (y1 < 0x100) {
        if (y1 < 0x80) {
            if (y1 < 0) {
                y1 = 0;
            }

            pn->spr.y0 = y1;
            pn->spr.h = 0x80 - y1;
            pn->spr.u0 = ((ang - 0x400) * 0x140) / span;
            AddPrim(ot, &pn->texWindow);
            AddPrim(ot, &pn->spr);
            AddPrim(ot, &pn->drawMode);
            pn->t1.y0 = 0x80;
            pn->t1.h = 0x80;
            AddPrim(ot, &pn->t1);
        } else {
            pn->t1.y0 = y1;
            pn->t1.h = 0x100 - y1;
            AddPrim(ot, &pn->t1);
        }
    }

    SetRotMatrix(&D_80142C08_viewMatrix);
    SetTransMatrix(&D_80142C08_viewMatrix);
    SetGeomScreen(D_8014039E_geomScreen);
    SetGeomOffset(D_80140412_geomOffsetX, D_80140414_geomOffsetY);

    if (!(D_801403F8_raceFlags & 0x400)) {
        D_80140398_terrainPrimIdx = TERRAIN_BUF_WORDS;
        D_80140460_modelPrimWords = 0;
        pp = D_801403FC_terrainPrimBufs;

        if (D_801403D0_bufIdx != 0) {
            pp += TERRAIN_BUF_WORDS;
        }

        D_80140388_terrainPrims = pp;
        D_80140464_modelPrimCursor = &D_80173E00_cellShapePrimBufs[D_801403D0_bufIdx << 13];
    } else {
        D_80140398_terrainPrimIdx = TERRAIN_BUF_WORDS / 2;
        D_80140460_modelPrimWords = 0x400;
        pp = D_801403FC_terrainPrimBufs;

        if (D_801403D0_bufIdx != 0) {
            pp += TERRAIN_BUF_WORDS;
        }

        D_80140388_terrainPrims = pp;
        D_80140464_modelPrimCursor = &D_80173E00_cellShapePrimBufs[D_801403D0_bufIdx << 13];

        if (view) {
            D_80140388_terrainPrims = pp + TERRAIN_BUF_WORDS / 2;
            D_80140464_modelPrimCursor = D_80140464_modelPrimCursor + MODEL_PRIM_VIEW_BYTES;
        }
    }

    sv.vz = 0x200;
    sv.vx = 0x200;
    sv.vy = 0;
    ApplyRotMatrix(&sv, &d);
    m = ABS(d.vx);
    tm = ABS(d.vz);
    if (m < tm) {
        m = tm;
    }

    tm = ABS(d.vy);
    if (m < tm) {
        m = tm;
    }

    if (!(D_801403F8_raceFlags & 0x400)) {
        base = 0;
        lo2 = (D_8014039E_geomScreen >> 1) - m;
        mid2 = D_8014039E_geomScreen + 0x3600 + m;
        hi2 = mid2;
        mid1 = D_8014039E_geomScreen * 8 + 0x400;
    } else {
        base = 2;
        mid1 = 0x1000;
        mid2 = 0x2C00;
        lo2 = (D_8014039E_geomScreen >> 1) - m;
        hi2 = D_8014039E_geomScreen + 0x3600 + m;
    }

    // grid cell = distance band k (-1 = skip): base + (vz >= mid1) + (vz >= mid2), so 0 (near) / 1 without
    // raceFlags 0x400 and 2 (near) / 3 / 4 with it; Ski_DrawTerrainLod0..4 are numbered by this band, not by detail
    g = grid[0];
    y = GRID(D_80140360_camZ);
    sv.vz = (y << 7) + 0x200;

    for (j = 0; j < 9; j++) {
        x = GRID(D_80140358_camX);
        sv.vx = (x << 7) + 0x200;
        col = (u32)(sv.vx + 0x4000) >> 10;
        row = D_80140530_terrainBlockAvg[((sv.vz + 0x4000) >> 10) & 0x1F];

        for (i = 0; i < 9; i++) {
            t = col++;
            sv.vy = row[t & 0x1F];
            RotTrans(&sv, &o, flag);
            k = -1;
            // do/while (0): extra loop depth swaps the registers of m and row (s1/s4); needed for the byte match
            do { if (o.vz >= lo2 && o.vz < hi2) {
                q = (o.vz + m) * (D_80140410_viewWidth / 2) / D_8014039E_geomScreen;
                if (q >= ABS(o.vx) - m && q >= ABS(o.vy) - 0x200) {
                    k = base + (o.vz >= mid1) + (o.vz >= mid2);
                }
            } } while (0);

            *g++ = k;
            sv.vx += 0x400;
        }

        sv.vz += 0x400;
    }

    x = D_80142C08_viewMatrix.m[2][0];
    base = 1;

    if (x < 0) {
        base = 3;
        x = -x;
    }

    y = D_80142C08_viewMatrix.m[2][2];
    alt = 0;

    if (y < 0) {
        alt = 2;
        y = -y;
    }

    if (x < y) {
        base = alt;
    }

    switch (base) {
    case 0:
        g = &grid[0][0];
        y = GRID(D_80140360_camZ);

        for (j = 0; j < 9; j++) {
            up = g;

            if (j > 0) {
                up = g - 9;
            }

            dn = g;

            if (j < 8) {
                dn = g + 9;
            }

            x = GRID(D_80140358_camX);

            for (i = 0; i < 9; i++) {
                u16 l;
                u16 r;
                h = (s16)*g;
                hh = *g;

                if (h >= 0) {
                    l = hh;

                    if (i > 0) {
                        l = g[-1];
                    }

                    r = hh;

                    if (i < 8) {
                        r = g[1];
                    }

                    Ski_DrawCellShape_8011A454(x, y);

                    switch (h) {
                    default:
                        Ski_DrawTerrainLod0_8010A3F8(x, y, l - hh, r - hh, *up - hh, *dn - hh);
                        break;
                    case 1:
                        Ski_DrawTerrainLod1_8010BBA8(x, y);
                        break;
                    case 2:
                        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                        ((void (*)(s32, s32, s32, s32, s32, s32))Ski_DrawTerrainLod2_8010AFD4)(x, y, (s16)l - 2, (s16)r - 2, (s16)*up - 2, (s16)*dn - 2);
                        break;
                    case 3:
                        Ski_DrawTerrainLod3_8010BFC0(x, y, l - hh, r - hh, *up - hh, *dn - hh);
                        break;
                    case 4:
                        Ski_DrawTerrainLod4_8010C6D0(x, y);
                        break;
                    }
                }

                x += 8;
                g++;
                up++;
                dn++;
            }

            y += 8;
        }
        break;
    case 1:
        g = &grid[8][0];
        x = GRID(D_80140358_camX);

        for (i = 0; i < 9; i++) {
            up = g;

            if (i > 0) {
                up = g - 1;
            }

            dn = g;

            if (i < 8) {
                dn = g + 1;
            }

            y = GRID(D_80140360_camZ) + 0x40;

            for (j = 8; j >= 0; j--) {
                u16 l;
                u16 r;
                h = (s16)*g;
                hh = *g;

                if (h >= 0) {
                    l = hh;

                    if (j > 0) {
                        l = g[-9];
                    }

                    r = hh;

                    if (j < 8) {
                        r = g[9];
                    }

                    Ski_DrawCellShape_8011A454(x, y);

                    switch (h) {
                    default:
                        Ski_DrawTerrainLod0_8010A3F8(x, y, *up - hh, *dn - hh, l - hh, r - hh);
                        break;
                    case 1:
                        Ski_DrawTerrainLod1_8010BBA8(x, y);
                        break;
                    case 2:
                        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                        ((void (*)(s32, s32, s32, s32, s32, s32))Ski_DrawTerrainLod2_8010AFD4)(x, y, (s16)*up - 2, (s16)*dn - 2, (s16)l - 2, (s16)r - 2);
                        break;
                    case 3:
                        Ski_DrawTerrainLod3_8010BFC0(x, y, *up - hh, *dn - hh, l - hh, r - hh);
                        break;
                    case 4:
                        Ski_DrawTerrainLod4_8010C6D0(x, y);
                        break;
                    }
                }

                y -= 8;
                g -= 9;
                up -= 9;
                dn -= 9;
            }

            g += 82;
            x += 8;
        }
        break;
    case 2:
        g = &grid[8][8];
        y = GRID(D_80140360_camZ) + 0x40;

        for (j = 8; j >= 0; j--) {
            up = g;

            if (j > 0) {
                up = g - 9;
            }

            dn = g;

            if (j < 8) {
                dn = g + 9;
            }

            x = GRID(D_80140358_camX) + 0x40;

            for (i = 8; i >= 0; i--) {
                u16 l;
                u16 r;
                h = (s16)*g;
                hh = *g;

                if (h >= 0) {
                    l = hh;

                    if (i > 0) {
                        l = g[-1];
                    }

                    r = hh;

                    if (i < 8) {
                        r = g[1];
                    }

                    Ski_DrawCellShape_8011A454(x, y);

                    switch (h) {
                    default:
                        Ski_DrawTerrainLod0_8010A3F8(x, y, l - hh, r - hh, *up - hh, *dn - hh);
                        break;
                    case 1:
                        Ski_DrawTerrainLod1_8010BBA8(x, y);
                        break;
                    case 2:
                        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                        ((void (*)(s32, s32, s32, s32, s32, s32))Ski_DrawTerrainLod2_8010AFD4)(x, y, (s16)l - 2, (s16)r - 2, (s16)*up - 2, (s16)*dn - 2);
                        break;
                    case 3:
                        Ski_DrawTerrainLod3_8010BFC0(x, y, l - hh, r - hh, *up - hh, *dn - hh);
                        break;
                    case 4:
                        Ski_DrawTerrainLod4_8010C6D0(x, y);
                        break;
                    }
                }

                x -= 8;
                g--;
                up--;
                dn--;
            }

            y -= 8;
        }
        break;
    case 3:
        g = &grid[0][8];
        x = GRID(D_80140358_camX) + 0x40;

        for (i = 8; i >= 0; i--) {
            up = g;

            if (i > 0) {
                up = g - 1;
            }

            dn = g;

            if (i < 8) {
                dn = g + 1;
            }

            y = GRID(D_80140360_camZ);

            for (j = 0; j < 9; j++) {
                u16 l;
                u16 r;
                h = (s16)*g;
                hh = *g;

                if (h >= 0) {
                    l = hh;

                    if (j > 0) {
                        l = g[-9];
                    }

                    r = hh;

                    if (j < 8) {
                        r = g[9];
                    }

                    Ski_DrawCellShape_8011A454(x, y);

                    switch (h) {
                    default:
                        Ski_DrawTerrainLod0_8010A3F8(x, y, *up - hh, *dn - hh, l - hh, r - hh);
                        break;
                    case 1:
                        Ski_DrawTerrainLod1_8010BBA8(x, y);
                        break;
                    case 2:
                        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                        ((void (*)(s32, s32, s32, s32, s32, s32))Ski_DrawTerrainLod2_8010AFD4)(x, y, (s16)*up - 2, (s16)*dn - 2, (s16)l - 2, (s16)r - 2);
                        break;
                    case 3:
                        Ski_DrawTerrainLod3_8010BFC0(x, y, *up - hh, *dn - hh, l - hh, r - hh);
                        break;
                    case 4:
                        Ski_DrawTerrainLod4_8010C6D0(x, y);
                        break;
                    }
                }

                y += 8;
                g += 9;
                up += 9;
                dn += 9;
            }

            g -= 82;
            x -= 8;
        }
        break;
    }
}
