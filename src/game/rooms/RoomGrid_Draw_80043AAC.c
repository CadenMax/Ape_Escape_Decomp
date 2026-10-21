#include "ctx.h"
#include "game.h"
#include "roomgrid.h"

// gte_stsxy3_s8 / gte_stsz3_s8 / gte_ldsxy3_s8 (include/gte_extra.h): SXY0-2 / SZ1-3 stored to (or SXY0-2 loaded from) three 8-byte SVECTOR slots through one pointer

// gte_ldfc1 (include/gte_extra.h): the same register written to all three far-colour components

typedef struct {
    u32 cols[0x80];
    SVECTOR v[4];
    SVECTOR p[13];
    VECTOR mac;
    u16 uv[5];
    u16 pad2A2;
    u16 w;
    u16 h;
    s32 d0;
    s32 d1;
    s32 otz;
    u32 ci;
    u16 clut;
    u16 tpage;
    u16 code;
    u16 tpage2;
    u16 near;
    u16 far;
    u32 *ot;
    u32 cell;
    s32 tex;
    u16 x;
    u16 z;
    u8 pad2D4[4];
    s32 lim;
} Scratch;

#define ABS(x) ((x) < 0 ? -(x) : (x))

// s16 read as the low half of the word at p (lw/sll/sra, which combine turns back into lh); a
// separate expression from the plain field read, so the swap branch's reload of the same field
// is not CSE'd into it (the sibling Model_Emit* functions use the same form)
#define LHW(p) ((s32)(*(u32 *)(p) << 16) >> 16)


extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern u32 D_800AF0C0_gridNearUVs0[];
extern u32 D_800AF100_gridNearUVs1[];
extern u32 D_800AF140_gridFarUVs[];

extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Gfx_EmitDepthCuedGT4_80044F14(s32);
extern void Gfx_EmitDepthCuedG4_80045C04(void);

void RoomGrid_Draw_80043AAC(void) {
    Scratch *s;
    u32 *src;
    s32 y;
    s32 x;
    s32 k;
    s32 r;
    s32 c;
    s32 m;
    s32 d;
    s32 x0;
    s32 x2;
    s32 x3;
    s32 mn;

    src = D_800EC060_roomGrid.colours;
    s = (Scratch *)0x1F800000;

    if (*(u32 *)D_800EC410_game.roomHeader & 1) {
        return;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    gte_ldfc1(0);

    for (y = 0; y < (u32)D_800EC060_roomGrid.colourCount; y++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[y]);
        gte_cc();
        gte_strgb(&s->cols[y]);
    }

    s->tpage = 0x18;
    s->w = D_800EC060_roomGrid.w;
    s->h = D_800EC060_roomGrid.d;
    s->lim = *(u16 *)((u8 *)D_800EC410_game.roomHeader + 0x16);
    s->near = *(u16 *)&D_800EC060_roomGrid.fogStart;
    s->far = *(u16 *)&D_800EC060_roomGrid.fogScale;
    s->ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot + 0x28;
    s->z = ((s->h >> 1) - (s->h >> 2)) << 10;
    // w in a scoped temporary: one lhu of s->w feeds all three terms
    { u32 w = s->w; s->x = (((w >> 1) - (w >> 2)) << 10) - (w << 9); }

    for (y = (s->h >> 1) - 1; y >= 0; y--) {
        s->z -= 0x400;
        s->x += s->w << 9;
        for (x = (s->w >> 1) - 1; x >= 0; x--) {
            s->x -= 0x400;
            s->v[0].vy = D_800EC060_roomGrid.heights[x * 2 + (s->w + 1) * (y * 2 + 1) + 1];
            s->v[0].vx = s->x + 0x200;
            s->v[0].vz = s->z + 0x200;
            gte_ldv0(&s->v[0]);
            gte_rtv0tr();

            if (D_800EC060_roomGrid.halfMap[y * s->w / 2 + x] == 0xFF) {
                continue;
            }

            gte_stlvnl(&s->mac);
            d = s->mac.vz;
            s->mac.vx = m = ABS(s->mac.vx);
            if (d < m * 2 - 0x800 || s->lim < d || d < -0x200 || m >= 0x1001) {
                continue;
            }

            k = 2;

            if (d >= 0xC01) {
                k = 1;
            }

            switch (k) {
            case 2:
                s->v[0].vx = s->x;
                s->v[0].vz = s->z;
                s->v[1].vx = s->v[0].vx + 0x200;
                s->v[1].vz = s->v[0].vz;
                s->v[2].vx = s->v[1].vx + 0x200;
                s->v[2].vz = s->v[0].vz;
                k = ((s->w + 1) << 1) * y + x * 2;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_ldv3c(&s->v[0]);
                gte_rtpt();
                k = k + (s->w + 1);
                s->v[0].vz += 0x200;
                s->v[1].vz += 0x200;
                s->v[2].vz += 0x200;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_stsxy3_s8(&s->p[0]);
                gte_stsz3_s8(&s->p[0].vz);
                gte_ldv3c(&s->v[0]);
                gte_rtpt();
                k = k + (s->w + 1);
                s->v[0].vz += 0x200;
                s->v[1].vz += 0x200;
                s->v[2].vz += 0x200;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_stsxy3_s8(&s->p[3]);
                gte_stsz3_s8(&s->p[3].vz);
                gte_ldv3c(&s->v[0]);
                gte_rtpt();
                gte_stsxy3(&s->p[6], &s->p[7], &s->p[8]);
                gte_stsz3(&s->p[6].vz, &s->p[7].vz, &s->p[8].vz);
                k = (s->w + 1) * (s->h + 1) + (s->w << 1) * y + x * 2;
                // x first, then z, as the target loads them
                { s32 xx; xx = s->x; xx += 0x100; d = s->z + 0x100; s->v[0].vx = xx; s->v[0].vz = d; }
                s->v[1].vx = s->v[0].vx + 0x200;
                s->v[1].vz = s->v[0].vz;
                s->v[2].vx = s->v[0].vx;
                s->v[2].vz = s->v[0].vz + 0x200;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + s->w];
                gte_ldv3c(&s->v[0]);
                gte_rtpt();
                gte_stsxy3_s8(&s->p[9]);
                gte_stsz3_s8(&s->p[9].vz);
                s->v[1].vz += 0x200;
                s->v[1].vy = D_800EC060_roomGrid.heights[k + s->w + 1];
                gte_ldv0(&s->v[1]);
                gte_rtps();
                gte_stsxy(&s->p[12]);
                gte_stsz(&s->p[12].vz);

                for (r = 1; r >= 0; r--) {
                    for (c = 1; c >= 0; c--) {
                        s->cell = D_800EC060_roomGrid.cells[s->w * (y * 2 + r) + x * 2 + c];
                        if (!(s->cell & 1)) {
                            continue;
                        }

                        s->tex = (s->cell >> 3) & 0xF;
                        k = r * 3 + c;
                        s->clut = ((u16)s->tex + 0xF0) << 6 | 0x37;
                        s->v[0] = s->p[k];
                        s->v[1] = s->p[k + 3];
                        s->v[2] = s->p[r * 2 + 9 + c];
                        s->v[3] = s->p[k + 4];
                        gte_ldsxy3_s8(&s->v[0]);
                        gte_nclip();
                        gte_stopz(&s->d0);
                        gte_ldsxy0(*(u32 *)&s->v[3]);
                        gte_nclip();
                        gte_stopz(&s->d1);

                        if (s->d0 < 0 && s->d1 > 0) {
                            goto half2;
                        }

                        // x1 and mx are per-test locals; x0, x2, x3 and mn are shared
                        {
                            s32 x1, mx;
                            x0 = s->v[0].vx;
                            x1 = LHW(&s->v[1].vx);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vx;
                            }

                            x2 = s->v[2].vx;
                            x3 = LHW(&s->v[3].vx);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vx;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x180) {
                                goto half2;
                            }
                        }

                        {
                            s32 x1, mx;
                            x0 = s->v[0].vy;
                            x1 = LHW(&s->v[1].vy);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vy;
                            }

                            x2 = s->v[2].vy;
                            x3 = LHW(&s->v[3].vy);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vy;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x100) {
                                goto half2;
                            }
                        }

                        s->ci = D_800EC060_roomGrid.colourIndices[(s->w * (y * 2 + r) + x * 2 + c) * 2];

                        if ((s->cell >> 1) & 1) {
                            *(u32 *)&s->uv[0] = D_800AF0C0_gridNearUVs0[((s->cell >> 7) & 0xF) * 2];
                            *(u32 *)&s->uv[2] = D_800AF0C0_gridNearUVs0[((s->cell >> 7) & 0xF) * 2 + 1];
                            // block-local t keeps the texture offset out of x0's register
                            { s32 t; t = (s->tex % 4) << 6 | (s->tex / 4) << 14;
                            t |= t << 16;
                            *(u32 *)&s->uv[0] += t;
                            *(u32 *)&s->uv[2] += t; }
                            Gfx_EmitDepthCuedGT4_80044F14(3);
                        } else {
                            Gfx_EmitDepthCuedG4_80045C04();
                        }

                    half2:
                        s->v[1] = s->p[r * 2 + 9 + c];
                        s->v[2] = s->p[k + 1];
                        gte_ldsxy3_s8(&s->v[0]);
                        gte_nclip();
                        gte_stopz(&s->d0);
                        gte_ldsxy0(*(u32 *)&s->v[3]);
                        gte_nclip();
                        gte_stopz(&s->d1);

                        if (s->d0 < 0 && s->d1 > 0) {
                            continue;
                        }

                        {
                            s32 x1, mx;
                            x0 = s->v[0].vx;
                            x1 = LHW(&s->v[1].vx);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vx;
                            }

                            x2 = s->v[2].vx;
                            x3 = LHW(&s->v[3].vx);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vx;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x180) {
                                continue;
                            }
                        }

                        {
                            s32 x1, mx;
                            x0 = s->v[0].vy;
                            x1 = LHW(&s->v[1].vy);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vy;
                            }

                            x2 = s->v[2].vy;
                            x3 = LHW(&s->v[3].vy);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vy;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x100) {
                                continue;
                            }
                        }

                        s->ci = D_800EC060_roomGrid.colourIndices[(s->w * (y * 2 + r) + x * 2 + c) * 2 + 1];

                        if ((s->cell >> 1) & 1) {
                            *(u32 *)&s->uv[0] = D_800AF100_gridNearUVs1[((s->cell >> 7) & 0xF) * 2];
                            *(u32 *)&s->uv[2] = D_800AF100_gridNearUVs1[((s->cell >> 7) & 0xF) * 2 + 1];
                            { s32 t; t = (s->tex % 4) << 6 | (s->tex / 4) << 14;
                            t |= t << 16;
                            *(u32 *)&s->uv[0] += t;
                            *(u32 *)&s->uv[2] += t; }
                            Gfx_EmitDepthCuedGT4_80044F14(3);
                        } else {
                            Gfx_EmitDepthCuedG4_80045C04();
                        }
                    }
                }
                break;
            case 1:
                s->v[0].vx = s->x;
                s->v[0].vz = s->z;
                s->v[1].vx = s->v[0].vx + 0x200;
                s->v[1].vz = s->v[0].vz;
                s->v[2].vx = s->v[1].vx + 0x200;
                s->v[2].vz = s->v[0].vz;
                k = ((s->w + 1) << 1) * y + x * 2;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
                gte_rtpt();
                k = k + (s->w + 1);
                s->v[0].vz += 0x200;
                s->v[1].vz += 0x200;
                s->v[2].vz += 0x200;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_stsxy3(&s->p[0], &s->p[1], &s->p[2]);
                gte_stsz3(&s->p[0].vz, &s->p[1].vz, &s->p[2].vz);
                gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
                gte_rtpt();
                k = k + (s->w + 1);
                s->v[0].vz += 0x200;
                s->v[1].vz += 0x200;
                s->v[2].vz += 0x200;
                s->v[0].vy = D_800EC060_roomGrid.heights[k];
                s->v[1].vy = D_800EC060_roomGrid.heights[k + 1];
                s->v[2].vy = D_800EC060_roomGrid.heights[k + 2];
                gte_stsxy3(&s->p[3], &s->p[4], &s->p[5]);
                gte_stsz3(&s->p[3].vz, &s->p[4].vz, &s->p[5].vz);
                gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
                gte_rtpt();
                gte_stsxy3(&s->p[6], &s->p[7], &s->p[8]);
                gte_stsz3(&s->p[6].vz, &s->p[7].vz, &s->p[8].vz);

                for (r = 1; r >= 0; r--) {
                    for (c = 1; c >= 0; c--) {
                        s->cell = D_800EC060_roomGrid.cells[s->w * (y * 2 + r) + x * 2 + c];
                        if (!(s->cell & 1)) {
                            continue;
                        }

                        s->tex = (s->cell >> 3) & 0xF;
                        k = r * 3 + c;
                        s->clut = ((u16)s->tex + 0xF0) << 6 | 0x37;

                        switch ((s->cell >> 2) & 1) {
                        case 0:
                            s->v[0] = s->p[k];
                            s->v[1] = s->p[k + 3];
                            s->v[2] = s->p[k + 1];
                            s->v[3] = s->p[k + 4];
                            break;
                        case 1:
                            s->v[0] = s->p[k + 3];
                            s->v[1] = s->p[k + 4];
                            s->v[2] = s->p[k];
                            s->v[3] = s->p[k + 1];
                            break;
                        }

                        gte_ldsxy3_s8(&s->v[0]);
                        gte_nclip();
                        gte_stopz(&s->d0);
                        gte_ldsxy0(*(u32 *)&s->v[3]);
                        gte_nclip();
                        gte_stopz(&s->d1);

                        if (s->d0 < 0 && s->d1 > 0) {
                            continue;
                        }

                        {
                            s32 x1, mx;
                            x0 = s->v[0].vx;
                            x1 = LHW(&s->v[1].vx);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vx;
                            }

                            x2 = s->v[2].vx;
                            x3 = LHW(&s->v[3].vx);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vx;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x180) {
                                continue;
                            }
                        }

                        {
                            s32 x1, mx;
                            x0 = s->v[0].vy;
                            x1 = LHW(&s->v[1].vy);
                            if (x1 < x0) {
                                x1 = x0;
                                x0 = s->v[1].vy;
                            }

                            x2 = s->v[2].vy;
                            x3 = LHW(&s->v[3].vy);
                            if (x3 < x2) {
                                x3 = x2;
                                x2 = s->v[3].vy;
                            }

                            mx = x3;
                            if (mx < x1) mx = x1;
                            mn = x2;
                            if (x0 < mn) mn = x0;
                            if (mx < 0 || mn > 0x100) {
                                continue;
                            }
                        }

                        *(u32 *)&s->uv[0] = D_800AF140_gridFarUVs[((s->cell >> 7) & 0xF) * 2];
                        *(u32 *)&s->uv[2] = D_800AF140_gridFarUVs[((s->cell >> 7) & 0xF) * 2 + 1];
                        { s32 t; t = (s->tex % 4) << 6 | (s->tex / 4) << 14;
                        t |= t << 16;
                        *(u32 *)&s->uv[0] += t;
                        *(u32 *)&s->uv[2] += t; }
                        {
                        s32 j = s->w * (y * 2 + r) + x * 2 + c;

                        switch ((s->cell >> 2) & 1) {
                        case 0:
                            s->ci = *(u16 *)&D_800EC060_roomGrid.colourIndices[j * 2];
                            s->ci |= D_800EC060_roomGrid.colourIndices[j * 2 + 1] & 0xFFFF0000;
                            break;
                        case 1: {
                            u32 w0 = D_800EC060_roomGrid.colourIndices[j * 2];
                            u32 w1 = D_800EC060_roomGrid.colourIndices[j * 2 + 1];
                            // rotate the UVs through the spare slot uv[4], stored back after ci
                            s->uv[4] = s->uv[0];
                            s->uv[0] = s->uv[1];
                            s->uv[1] = s->uv[3];
                            s->uv[3] = s->uv[2];
                            s->ci = ((w0 & 0xFF) << 16) | ((w0 & 0xFF00) >> 8) | ((w1 & 0xFF0000) << 8) |
                                    ((w1 >> 16) & 0xFF00);
                            s->uv[2] = s->uv[4];
                            break;
                        }
                        }
                        }

                        if ((s->cell >> 1) & 1) {
                            Gfx_EmitDepthCuedGT4_80044F14(0);
                        } else {
                            Gfx_EmitDepthCuedG4_80045C04();
                        }
                    }
                }
                break;
            }
        }
    }

    // Never runs ((u16)y >> 16 is 0) and combine deletes it, but this second assignment of s
    // stops combine from treating s as the constant 0x1F800000: with s known, combine rewrites
    // s + 0x200 as s | 0x200 and the s16 scratch reads stay lhu/sll/sra instead of lh.
    if ((u16)y >> 16) {
        s = (Scratch *)x;
        Gfx_EmitDepthCuedGT4_80044F14((s32)s);
    }
}
