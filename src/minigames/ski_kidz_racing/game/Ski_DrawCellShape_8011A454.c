#include "ctx.h"

typedef struct {
    s16 sx;
    s16 sy;
    s16 z;
    u16 flag;
} SPEnt;

typedef struct {
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 uv3;
    u16 uv4;
    u16 uv5;
} TexQ;

typedef struct {
    u8 addr[3];
    u8 len;
    u32 rgbc;
    u32 xy0;
    u32 xy1;
    u32 xy2;
} PolyF3;

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
} PolyFT3;

typedef struct {
    u8 addr[3];
    u8 len;
    u32 rgbc;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
} PolyF4;

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad2;
} PolyFT3s;

typedef struct {
    u8 addr[3];
    u8 len;
    u32 rgbc;
    u32 xy0;
    u32 xy1;
} LineF2;

extern s16 D_8014039E_geomScreen;
extern u8 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern u16 D_801403F8_raceFlags;
extern u16 D_80140400_viewHeight;
extern u16 D_80140410_viewWidth;
extern s16 D_80140460_modelPrimWords;
extern u8 *D_80140464_modelPrimCursor;
extern s32 *D_8014047C_cellIndex;
extern s16 *D_80140480_cellShapes;
extern u32 *D_80140498_cellOtBase;
extern SVECTOR D_8014028C_sphereLightDir;
extern TexQ D_801000F0_cellShapeTex[][2];
extern s16 D_8013906C_sinTable[];
extern MATRIX D_80142C08_viewMatrix;
extern u8 D_80177E00_cellShadeColors[64][4];

extern s16 Ski_Atan2_8011DD7C(s32, s32);
extern void AddPrim(u32 *, void *);
extern SVECTOR *ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 AverageZ3(s32, s32, s32);

// The screen-space vertex cache on the scratchpad.
#define SP ((SPEnt *)0x1F800000)

// OTZ read with the destination named as an INPUT, not an output: the target
// reloads the (never-set) variable's stack slot into a spill register, overwrites
// it with mfc2 and branches on that same register with no store back, which is
// what reload does when it thinks the register still holds the variable.
// "=r" gets a different register and "=r" + "0" keeps a dead store in the delay slot.
// mtc2 x3 with no nops between (gte_ldsxy3_n in gte_extra.h has them).
// SXY0-2 to a stride-8 SPEnt run, SZ1-3 to a word array.

void Ski_DrawCellShape_8011A454(s32 x, s32 z) {
    VECTOR pad; // never used: holds the unused 16 bytes at sp+0x10 in the target frame
    s32 sz[3];
    s16 *hdr;
    SPEnt *e;
    s16 *cmd;
    u8 *pr;
    s16 i;
    s16 n;
    s16 zmin;
    u16 h;
    s32 c;
    SPEnt *b;
    s16 op;
    SPEnt *a;
    SPEnt *cc;
    SPEnt *d;

    hdr = D_80140480_cellShapes + D_8014047C_cellIndex[((((z >> 3) + 0x20) & 0x3F) << 6) | (((x >> 3) + 0x20) & 0x3F)];
    h = D_80140400_viewHeight + 0x20;
    zmin = D_8014039E_geomScreen >> 3;
    // cmd first walks the vertex list, then the command list after it: one
    // pointer for both is what puts it in $t1 in the first loop as well.
    cmd = hdr + 2;
    gte_ldv3c((SVECTOR *)cmd);
    n = hdr[0];
    if (n == 0) {
        return;
    }

    gte_rtpt_b();
    e = SP;

    if (n >= 0xFC) {
        for (;;) {
        }
    }

    cmd += 12;
    i = n - 1;
    gte_stsxy3_sz3(e, sz);

    while (i >= 0) {
        gte_ldv3c((SVECTOR *)cmd);
        c = 0;

        if ((u16)e->sx > D_80140410_viewWidth) {
            if (e->sx < 0) {
                c = 0x10000;
            } else {
                c = 0x20000;
            }
        }

        gte_rtpt_b();

        if ((u16)(e->sy + 0x10) > h) {
            if (e->sy < 0) {
                c |= 0x40000;
            } else {
                c |= 0x80000;
            }
        }

        c |= sz[0] - D_8014039E_geomScreen;
        if (c < 0) {
            c = 0x1F0000;
        } else if (c & 0x4000) {
            c = (c & 0xFFFF0000) | 0x3FFF;
        }

        *(s32 *)&e->z = c;
        e++;
        c = 0;

        if ((u16)e->sx > 0x140) {
            if (e->sx < 0) {
                c = 0x10000;
            } else {
                c = 0x20000;
            }
        }

        if ((u16)(e->sy + 0x10) > h) {
            if (e->sy < 0) {
                c |= 0x40000;
            } else {
                c |= 0x80000;
            }
        }

        c |= sz[1] - D_8014039E_geomScreen;
        if (c < 0) {
            c = 0x1F0000;
        } else if (c & 0x4000) {
            c = (c & 0xFFFF0000) | 0x3FFF;
        }

        *(s32 *)&e->z = c;
        e++;
        c = 0;

        if ((u16)e->sx > 0x140) {
            if (e->sx < 0) {
                c = 0x10000;
            } else {
                c = 0x20000;
            }
        }

        if ((u16)(e->sy + 0x10) > h) {
            if (e->sy < 0) {
                c |= 0x40000;
            } else {
                c |= 0x80000;
            }
        }

        c |= sz[2] - D_8014039E_geomScreen;
        if (c < 0) {
            c = 0x1F0000;
        } else if (c & 0x4000) {
            c = (c & 0xFFFF0000) | 0x3FFF;
        }

        *(s32 *)&e->z = c;
        e++;
        cmd += 12;
        i -= 3;
        gte_stsxy3_sz3(e, sz);
    }

    D_80140498_cellOtBase = (u32 *)(D_801403A4_curOt + 0x1074);
    pr = D_80140464_modelPrimCursor;
    n = hdr[1];
    cmd = (s16 *)((u8 *)hdr + (hdr[0] * 8 + 4));

    for (i = 0; i < n; i++) {
        op = *cmd;
        switch (op) {
        default:
            cmd += 2;
            break;
        case 1: {
            u16 col;
            u16 col2;
            // zz before tx: the two tie on priority and the lower pseudo gets $a3.
            s32 zz;
            u16 tx;
            TexQ *t;

            col = cmd[6];
            tx = cmd[1];
            a = &SP[cmd[2]];
            b = &SP[cmd[3]];
            cc = &SP[cmd[4]];
            d = &SP[cmd[5]];
            col2 = cmd[7];
            cmd += 8;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            zz = (a->z + b->z) >> 5;
            if (zz >= zmin) {
                D_80140460_modelPrimWords += 10;
                if (D_80140460_modelPrimWords > 0x800) {
                    break;
                }

                t = D_801000F0_cellShapeTex[(tx >> 8) & 0xFF];

                if (a->sx >= b->sx) {
                    col = col2;
                    t++;
                }

                ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
                ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
                ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
                ((PolyFT4 *)pr)->xy3 = *(u32 *)d;
                *(u32 *)&((PolyFT4 *)pr)->r0 = *(u32 *)D_80177E00_cellShadeColors[(s16)col];
                *(u32 *)&((PolyFT4 *)pr)->uv0 = *(u32 *)&t->uv0;
                *(u32 *)&((PolyFT4 *)pr)->uv1 = *(u32 *)&t->uv1;
                ((PolyFT4 *)pr)->uv2 = t->uv2;
                ((PolyFT4 *)pr)->uv3 = t->uv3;
                ((PolyFT4 *)pr)->code = 0x2C;
                ((PolyFT4 *)pr)->len = 9;
                // pr is bumped before the call, which is passed the old value
                // (a plain call-then-bump keeps the bump after the call).
                {
                    u8 *p = pr;
                    pr += sizeof(PolyFT4);
                    AddPrim(D_80140498_cellOtBase - zz, p);
                }
            } else {
                s32 mab;
                s32 mcd;
                u32 rgb;

                D_80140460_modelPrimWords += 0x14;
                if (D_80140460_modelPrimWords > 0x800) {
                    break;
                }

                mab = ((*(s32 *)a + *(s32 *)b) >> 1) & 0x7FFF7FFF;
                mcd = ((*(s32 *)cc + *(s32 *)d) >> 1) & 0x7FFF7FFF;
                t = D_801000F0_cellShapeTex[(tx >> 8) & 0xFF];

                if (a->sx >= b->sx) {
                    col = col2;
                    t++;
                }

                ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
                ((PolyFT4 *)pr)->xy1 = mab;
                ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
                ((PolyFT4 *)pr)->xy3 = mcd;
                rgb = *(u32 *)D_80177E00_cellShadeColors[(s16)col];
                *(u32 *)&((PolyFT4 *)pr)->r0 = rgb;
                ((PolyFT4 *)pr)->clut = t->clut;
                ((PolyFT4 *)pr)->tpage = t->tpage;
                ((PolyFT4 *)pr)->uv0 = t->uv0;
                ((PolyFT4 *)pr)->uv1 = t->uv4;
                ((PolyFT4 *)pr)->uv2 = t->uv2;
                ((PolyFT4 *)pr)->uv3 = t->uv5;
                ((PolyFT4 *)pr)->code = 0x2C;
                ((PolyFT4 *)pr)->len = 9;
                AddPrim(D_80140498_cellOtBase - ((a->z + a->z + a->z + b->z) >> 6), pr);
                pr += sizeof(PolyFT4);
                ((PolyFT4 *)pr)->xy0 = mab;
                ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
                ((PolyFT4 *)pr)->xy2 = mcd;
                ((PolyFT4 *)pr)->xy3 = *(u32 *)d;
                *(u32 *)&((PolyFT4 *)pr)->r0 = rgb;
                ((PolyFT4 *)pr)->clut = t->clut;
                ((PolyFT4 *)pr)->tpage = t->tpage;
                ((PolyFT4 *)pr)->uv0 = t->uv4;
                ((PolyFT4 *)pr)->uv1 = t->uv1;
                ((PolyFT4 *)pr)->uv2 = t->uv5;
                ((PolyFT4 *)pr)->uv3 = t->uv3;
                ((PolyFT4 *)pr)->code = 0x2C;
                ((PolyFT4 *)pr)->len = 9;
                AddPrim(D_80140498_cellOtBase - ((a->z + b->z + b->z + b->z) >> 6), pr);
                pr += sizeof(PolyFT4);
            }
            break;
        }
        case 0x64: {
            s16 r;
            s32 az;
            s16 w;
            s16 uva;
            s16 uvb;
            s16 du;
            s16 step;
            s16 cost;
            s16 th;
            s16 k;
            s32 ang;
            u16 cx;
            u16 cy;
            u32 cxy;
            s16 px;
            s16 py;
            u32 *ot;

            r = cmd[2];
            a = &SP[cmd[1]];
            cmd += 4;
            az = a->z;
            if (az == 0) {
                break;
            }

            r = r * (D_8014039E_geomScreen << 1) / (D_8014039E_geomScreen + az);

            if (a->flag & 0x10) {
                break;
            }

            if ((u16)(a->sx + r) > (u16)(D_80140410_viewWidth + r * 2)) {
                break;
            }

            if ((u16)(a->sy + r) > (u16)(D_80140400_viewHeight + r * 2)) {
                break;
            }

            if (r < 0xC) {
                step = 0x80;
                cost = 0x40;
            } else if (r < 0x30) {
                step = 0x40;
                cost = 0x80;
            } else if (r < 0x60 || (D_801403F8_raceFlags & 0x400)) {
                step = 0x2B;
                cost = 0xC0;
            } else {
                step = 0x20;
                cost = 0x100;
            }

            D_80140460_modelPrimWords += cost;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ApplyMatrixSV(&D_80142C08_viewMatrix, &D_8014028C_sphereLightDir, (SVECTOR *)sz);

            if (((SVECTOR *)sz)->vz >= 0) {
                w = 0x400 - ((SVECTOR *)sz)->vz;
                if (w >= 0x400) {
                    w = 0x3F0;
                }

                uva = -0x5000;
                ((SVECTOR *)sz)->vx = -((SVECTOR *)sz)->vx;
                ((SVECTOR *)sz)->vy = -((SVECTOR *)sz)->vy;
            } else {
                w = -0x400 - ((SVECTOR *)sz)->vz;
                if (w < -0x3DF) {
                    w = -0x3F0;
                }

                uva = -0x4FC1;
            }

            ang = -Ski_Atan2_8011DD7C(((SVECTOR *)sz)->vx, ((SVECTOR *)sz)->vy);
            du = 0x20;
            uvb = -0x5000;
            k = 0;
            th = (ang + 0x400) >> 2;
            ot = D_80140498_cellOtBase - (a->z >> 4);
            cx = a->sx + ((((SVECTOR *)sz)->vx * r) >> 10);
            cy = a->sy + ((((SVECTOR *)sz)->vy * r) >> 10);
            // cxy rebuilt from the sums rather than from cx / cy: cx and cy then
            // count fewer uses and lose the register-allocation race to cxy.
            cxy = (u16)(a->sx + ((((SVECTOR *)sz)->vx * r) >> 10)) | ((u16)(a->sy + ((((SVECTOR *)sz)->vy * r) >> 10)) << 16);
            px = a->sx + ((D_8013906C_sinTable[th & 0x3FF] * r) >> 10);
            py = a->sy + ((D_8013906C_sinTable[(th + 0x100) & 0x3FF] * r) >> 10);
            do {
                *(u32 *)&((PolyFT3s *)pr)->x0 = cxy;
                ((PolyFT3s *)pr)->x1 = px;
                ((PolyFT3s *)pr)->y1 = py;
                ((PolyFT3s *)pr)->x2 = px = a->sx + ((D_8013906C_sinTable[(s16)(th + step) & 0x3FF] * r) >> 10);
                k += step;
                ((PolyFT3s *)pr)->y2 = py = a->sy + ((D_8013906C_sinTable[((s16)(th + step) + 0x100) & 0x3FF] * r) >> 10);
                th += step;

                if (cx < D_80140410_viewWidth || (u16)((PolyFT3s *)pr)->x1 < D_80140410_viewWidth || (u16)px < D_80140410_viewWidth ||
                    cy < D_80140400_viewHeight || (u16)((PolyFT3s *)pr)->y1 < D_80140400_viewHeight || (u16)py < D_80140400_viewHeight) {
                    ((PolyFT3s *)pr)->tpage = 0x95;
                    ((PolyFT3s *)pr)->clut = 0x7898;
                    ((PolyFT3s *)pr)->uv1 = uvb + du;
                    ((PolyFT3s *)pr)->uv0 = uva;
                    uvb ^= 0x700;
                    uva ^= 0x700;
                    du = 0x20 - ((D_8013906C_sinTable[k & 0x3FF] * w) >> 15);
                    ((PolyFT3s *)pr)->code = 0x25;
                    ((PolyFT3s *)pr)->uv2 = uvb + du;
                    ((PolyFT3s *)pr)->len = 7;
                    AddPrim(ot, pr);
                    pr += sizeof(PolyFT3s);
                } else {
                    uvb ^= 0x700;
                    uva ^= 0x700;
                }
            } while (k < 0x400);
            break;
        }
        case 0x21: {
            u32 col;
            u32 col2;
            s32 opz;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            col = *(u32 *)&cmd[4];
            col2 = *(u32 *)&cmd[6];
            gte_nclip_b();
            cmd += 8;

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                col = col2;
            }

            D_80140460_modelPrimWords += 5;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyF3 *)pr)->xy0 = *(u32 *)a;
            ((PolyF3 *)pr)->xy1 = *(u32 *)b;
            ((PolyF3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyF3 *)pr)->rgbc = col | 0x20000000;
            ((PolyF3 *)pr)->len = 4;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyF3);
            break;
        }
        case 0x25: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            tp = cmd[4];
            cl = cmd[5];
            gte_nclip_b();
            cmd += 12;

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz >= 0) {
                uv = (u16 *)cmd - 6;
            } else {
                uv = (u16 *)cmd - 3;
            }

            D_80140460_modelPrimWords += 8;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT3 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT3 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT3 *)pr)->uv0 = uv[0];
            ((PolyFT3 *)pr)->uv1 = uv[1];
            ((PolyFT3 *)pr)->uv2 = uv[2];
            ((PolyFT3 *)pr)->code = 0x25;
            ((PolyFT3 *)pr)->tpage = tp;
            ((PolyFT3 *)pr)->clut = cl;
            ((PolyFT3 *)pr)->len = 7;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyFT3);
            break;
        }
        case 0x26: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;
            s32 g;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            tp = cmd[4];
            cl = cmd[5];
            gte_nclip_b();
            cmd += 14;

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz >= 0) {
                uv = (u16 *)cmd - 8;
                g = ((u8 *)cmd)[-4];
            } else {
                uv = (u16 *)cmd - 5;
                g = ((u8 *)cmd)[-3];
            }

            D_80140460_modelPrimWords += 8;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT3 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT3 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT3 *)pr)->uv0 = uv[0];
            ((PolyFT3 *)pr)->uv1 = uv[1];
            ((PolyFT3 *)pr)->uv2 = uv[2];
            *(u16 *)&((PolyFT3 *)pr)->r0 = g | (g << 8);
            *(u16 *)&((PolyFT3 *)pr)->b0 = g | 0x2400;
            ((PolyFT3 *)pr)->tpage = tp;
            ((PolyFT3 *)pr)->clut = cl;
            ((PolyFT3 *)pr)->len = 7;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyFT3);
            break;
        }
        case 0x29: {
            u32 col;
            s32 opz;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            cmd += 10;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz >= 0) {
                col = (u16)cmd[-5] | (cmd[-4] << 16);
            } else {
                col = (u16)cmd[-3] | (cmd[-2] << 16);
            }

            D_80140460_modelPrimWords += 6;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyF4 *)pr)->xy0 = *(u32 *)a;
            ((PolyF4 *)pr)->xy1 = *(u32 *)b;
            ((PolyF4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyF4 *)pr)->xy3 = *(u32 *)d;
            ((PolyF4 *)pr)->rgbc = col | 0x28000000;
            ((PolyF4 *)pr)->len = 5;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z + cc->z + d->z) >> 6), pr);
            pr += sizeof(PolyF4);
            break;
        }
        case 0x2D: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            tp = cmd[5];
            cl = cmd[6];
            cmd += 16;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz >= 0) {
                uv = (u16 *)cmd - 9;
            } else {
                uv = (u16 *)cmd - 5;
            }

            D_80140460_modelPrimWords += 10;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT4 *)pr)->xy3 = *(u32 *)d;
            ((PolyFT4 *)pr)->uv0 = uv[0];
            ((PolyFT4 *)pr)->uv1 = uv[1];
            ((PolyFT4 *)pr)->uv2 = uv[2];
            ((PolyFT4 *)pr)->uv3 = uv[3];
            ((PolyFT4 *)pr)->tpage = tp;
            ((PolyFT4 *)pr)->clut = cl;
            ((PolyFT4 *)pr)->code = 0x2D;
            ((PolyFT4 *)pr)->len = 9;
            AddPrim(D_80140498_cellOtBase - ((a->z + d->z) >> 5), pr);
            pr += sizeof(PolyFT4);
            break;
        }
        case 0x2E: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;
            s32 g;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            tp = cmd[5];
            cl = cmd[6];
            cmd += 16;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz >= 0) {
                uv = (u16 *)cmd - 9;
                g = ((u8 *)cmd)[-2];
            } else {
                uv = (u16 *)cmd - 5;
                g = ((u8 *)cmd)[-1];
            }

            D_80140460_modelPrimWords += 10;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT4 *)pr)->xy3 = *(u32 *)d;
            ((PolyFT4 *)pr)->uv0 = uv[0];
            ((PolyFT4 *)pr)->uv1 = uv[1];
            ((PolyFT4 *)pr)->uv2 = uv[2];
            ((PolyFT4 *)pr)->uv3 = uv[3];
            *(u16 *)&((PolyFT4 *)pr)->r0 = g | (g << 8);
            ((PolyFT4 *)pr)->tpage = tp;
            ((PolyFT4 *)pr)->clut = cl;
            *(u16 *)&((PolyFT4 *)pr)->b0 = g | 0x2C00;
            ((PolyFT4 *)pr)->len = 9;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z + cc->z + d->z) >> 6), pr);
            pr += sizeof(PolyFT4);
            break;
        }
        case (s16)0x8021: {
            u32 col;
            s32 opz;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            col = *(u32 *)&cmd[4];
            cmd += 6;
            gte_nclip_b();

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 5;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyF3 *)pr)->xy0 = *(u32 *)a;
            ((PolyF3 *)pr)->xy1 = *(u32 *)b;
            ((PolyF3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyF3 *)pr)->rgbc = col | 0x20000000;
            ((PolyF3 *)pr)->len = 4;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyF3);
            break;
        }
        case (s16)0x8029: {
            u32 col;
            s32 opz;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            col = (u16)cmd[5] | (cmd[6] << 16);
            cmd += 8;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 6;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyF4 *)pr)->xy0 = *(u32 *)a;
            ((PolyF4 *)pr)->xy1 = *(u32 *)b;
            ((PolyF4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyF4 *)pr)->xy3 = *(u32 *)d;
            ((PolyF4 *)pr)->rgbc = col | 0x28000000;
            ((PolyF4 *)pr)->len = 5;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z + cc->z + d->z) >> 6), pr);
            pr += sizeof(PolyF4);
            break;
        }
        case (s16)0x8025: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            tp = cmd[4];
            cl = cmd[5];
            gte_nclip_b();
            uv = (u16 *)cmd + 6;
            cmd += 10;

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 8;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT3 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT3 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT3 *)pr)->uv0 = uv[0];
            ((PolyFT3 *)pr)->uv1 = uv[1];
            ((PolyFT3 *)pr)->uv2 = uv[2];
            ((PolyFT3 *)pr)->code = 0x25;
            ((PolyFT3 *)pr)->tpage = tp;
            ((PolyFT3 *)pr)->clut = cl;
            ((PolyFT3 *)pr)->len = 7;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyFT3);
            break;
        }
        case (s16)0x8026: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;
            s32 g;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            tp = cmd[4];
            cl = cmd[5];
            gte_nclip_b();
            g = *(u8 *)&cmd[9];
            uv = (u16 *)cmd + 6;
            cmd += 10;

            if (a->flag & b->flag & cc->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 8;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT3 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT3 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT3 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT3 *)pr)->uv0 = uv[0];
            ((PolyFT3 *)pr)->uv1 = uv[1];
            ((PolyFT3 *)pr)->uv2 = uv[2];
            *(u16 *)&((PolyFT3 *)pr)->r0 = g | (g << 8);
            *(u16 *)&((PolyFT3 *)pr)->b0 = g | 0x2400;
            ((PolyFT3 *)pr)->tpage = tp;
            ((PolyFT3 *)pr)->clut = cl;
            ((PolyFT3 *)pr)->len = 7;
            AddPrim(D_80140498_cellOtBase - (AverageZ3(a->z, b->z, cc->z) >> 2), pr);
            pr += sizeof(PolyFT3);
            break;
        }
        case (s16)0x802D: {
            s16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            tp = cmd[5];
            cl = cmd[6];
            uv = (u16 *)cmd + 7;
            cmd += 12;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 10;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT4 *)pr)->xy3 = *(u32 *)d;

            if (tp != 0) {
                ((PolyFT4 *)pr)->tpage = tp;
                ((PolyFT4 *)pr)->uv0 = uv[0];
                ((PolyFT4 *)pr)->uv1 = uv[1];
                ((PolyFT4 *)pr)->uv2 = uv[2];
                ((PolyFT4 *)pr)->uv3 = uv[3];
                ((PolyFT4 *)pr)->clut = cl;
                ((PolyFT4 *)pr)->code = 0x2D;
            } else {
                u32 rgb;

                if (D_801403D0_bufIdx == 0) {
                    rgb = 0x2C505858;
                    ((PolyFT4 *)pr)->tpage = 0x101;
                } else {
                    rgb = 0x2C706060;
                    ((PolyFT4 *)pr)->tpage = 0x111;
                }

                ((PolyFT4 *)pr)->uv0 = 0x6C18;
                ((PolyFT4 *)pr)->uv1 = 0x6CA8;
                // (s16) stores: the target builds these constants sign-extended (addiu); as u16 0xD418/0xD4A8 they become ori; needed for the byte match
                *(s16 *)&((PolyFT4 *)pr)->uv2 = -0x2BE8;
                *(s16 *)&((PolyFT4 *)pr)->uv3 = -0x2B58;
                *(u32 *)&((PolyFT4 *)pr)->r0 = rgb;
            }

            ((PolyFT4 *)pr)->len = 9;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z + cc->z + d->z) >> 6), pr);
            pr += sizeof(PolyFT4);
            break;
        }
        case (s16)0x802E: {
            u16 tp;
            u16 cl;
            s32 opz;
            u16 *uv;
            s32 g;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            cc = &SP[cmd[3]];
            gte_ldsxy3_nr(*(u32 *)a, *(u32 *)b, *(u32 *)cc);
            d = &SP[cmd[4]];
            gte_nclip_b();
            tp = cmd[5];
            cl = cmd[6];
            g = *(u8 *)&cmd[11];
            uv = (u16 *)cmd + 7;
            cmd += 12;

            if (a->flag & b->flag & cc->flag & d->flag) {
                break;
            }

            gte_stopz_io(opz);

            if (opz < 0) {
                break;
            }

            D_80140460_modelPrimWords += 10;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((PolyFT4 *)pr)->xy0 = *(u32 *)a;
            ((PolyFT4 *)pr)->xy1 = *(u32 *)b;
            ((PolyFT4 *)pr)->xy2 = *(u32 *)cc;
            ((PolyFT4 *)pr)->xy3 = *(u32 *)d;
            ((PolyFT4 *)pr)->uv0 = uv[0];
            ((PolyFT4 *)pr)->uv1 = uv[1];
            ((PolyFT4 *)pr)->uv2 = uv[2];
            ((PolyFT4 *)pr)->uv3 = uv[3];
            *(u16 *)&((PolyFT4 *)pr)->r0 = g | (g << 8);
            ((PolyFT4 *)pr)->tpage = tp;
            ((PolyFT4 *)pr)->clut = cl;
            *(u16 *)&((PolyFT4 *)pr)->b0 = g | 0x2C00;
            ((PolyFT4 *)pr)->len = 9;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z + cc->z + d->z) >> 6), pr);
            pr += sizeof(PolyFT4);
            break;
        }
        case 0x40: {
            u32 col;

            a = &SP[cmd[1]];
            b = &SP[cmd[2]];
            col = (u16)cmd[3] | (cmd[4] << 16);
            cmd += 6;

            if (a->flag & b->flag) {
                break;
            }

            D_80140460_modelPrimWords += 4;
            if (D_80140460_modelPrimWords > 0x800) {
                break;
            }

            ((LineF2 *)pr)->xy0 = *(u32 *)a;
            ((LineF2 *)pr)->xy1 = *(u32 *)b;
            ((LineF2 *)pr)->rgbc = col | 0x40000000;
            ((LineF2 *)pr)->len = 3;
            AddPrim(D_80140498_cellOtBase - ((a->z + b->z) >> 5), pr);
            pr += sizeof(LineF2);
            break;
        }
        }
    }

    D_80140464_modelPrimCursor = pr;
}
