#include "ctx.h"
#include "tag24.h"

typedef union {
    u32 w;
    struct { s16 x, y; } d;
} SXY;

typedef union {
    u32 w;
    struct { s16 z, pad; } f;
} SZ;

typedef struct {
    SXY sxy;
    SZ z;
} QVert;

typedef struct {
    QVert v[4];
    u32 col[4];
    u32 t0;
    u32 t1;
    u32 t23;
    u8 code;
} GQuad;

typedef struct {
    CVECTOR cols[0x80];
    QVert v[4];
    u8 pad220[0x298 - 0x220];
    u16 uv[4];
    u8 pad2A0[0x2A8 - 0x2A0];
    s32 d0;
    s32 d1;
    s32 otz;
    u8 ci[4];
    u16 clut;
    u16 tpage;
    u16 code;
    u16 tpage2;
    u16 near;
    u8 pad2C2[2];
    u32 *ot;
    u8 pad2C8[0x2DC - 0x2C8];
    s32 dc;
    u8 pad2E0[0x33C - 0x2E0];
    GQuad q;
    u8 pad37C[0x3F4 - 0x37C];
    u8 depth;
} Scratch;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 mode;
    u32 rgb0;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
    u32 rgb2;
    u32 xy2;
    u32 rgb3;
    u32 xy3;
} FogG4;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 uvc0;
    u32 rgb1;
    u32 xy1;
    u32 uvt1;
    u32 rgb2;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 rgb3;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyGT4;

extern u8 *D_800EC414_gamePrim;
extern u8 *Model_SubdivGT4_8001DB94(u32 *ot, u8 *prim, GQuad *q, s32 depth);

// colours are CVECTORs copied as whole words
// colour word read as a struct member: a varying-address struct read, which alias analysis
// keeps apart from a fixed-address scalar store (the *(u32 *)&q->col[0] stores below)
typedef struct { u32 w; } CW;
#define COLW(i) (((CW *)s)[i].w)
#define COL(i) (*(u32 *)&s->cols[i])
#define Q ((GQuad *)0x1F80033C)
#define PG ((PolyGT4 *)prim)
// volatile s16 read: combine leaves it as lhu + sll/sra instead of folding it into an lh;
// needed for the byte match
#define VH(x) (*(volatile s16 *)&(x))
// three SZ halfwords 8 bytes apart, read by ld_svzyx_m as vz, vy, vx (an asm read: cse can't
// fold the later >> 2 into the sign extension, and reorg won't pull the q constant past it);
// needed for the byte match
typedef struct {
    s16 vz;
    s16 pad0[3];
    s16 vy;
    s16 pad1[3];
    s16 vx;
} ZTrip;

// The textured counterpart of Gfx_EmitDepthCuedG4_80045C04: emits the ground-grid quad set up in the scratchpad
// (4 vertices, UVs, CLUT/tpage). The signs of the two NCLIP results (d0/d1), masked by `mask`, pick the path:
// both halves -> a GT4 (0x3C) with raw vertex colours; in the fog range it first links a depth-cued G4 (0x3A)
// and then the GT4 as semi-transparent 0x3E with dpcs-cued colours, both in the same OT slot (G4 ahead of the GT4).
// One half only -> that half as a GT3 (0x34). Quads past the d0/d1 limits (5000) go through Model_SubdivGT4_8001DB94.
// Called only by RoomGrid_Draw_80043AAC (also seen in PCSX-Redux).
void Gfx_EmitDepthCuedGT4_80044F14(s32 mask) {
    Scratch *s = (Scratch *)0x1F800000;
    s32 m;

    {
        // u8: m = t is then a zero-extension, not a plain copy, so cse keeps t and m apart;
        // needed for the byte match
        u8 t = (s->d0 >> 31) & 2;
        m = t;

        if (s->d1 > 0) {
            m = (t | 1) & mask;
        } else {
            m &= mask;
        }
    }

    switch (m) {
    case 0: {
        u8 *prim = D_800EC414_gamePrim;

        if (mask == 0 || s->d0 - s->d1 < 5000) {
            s32 z0, z1, z2, z3, n;
            u32 a;
            gte_ldsz0_m(&s->v[0].z.w);
            gte_ldsz1_m(&s->v[1].z.w);
            gte_ldsz2_m(&s->v[2].z.w);
            gte_ldsz3_m(&s->v[3].z.w);
            gte_avsz4();
            gte_stotz_m(&s->otz);
            n = s->near << 2;
            gte_ReadSZ4r(z0, z1, z2, z3);
            z0 = (z0 - n) << 2;
            z1 = (z1 - n) << 2;
            z2 = (z2 - n) << 2;
            z3 = (z3 - n) << 2;

            if (z0 < 0) {
                z0 = 0;
            }

            gte_ldszn_r(16, z0);

            if (z1 < 0) {
                z1 = 0;
            }

            gte_ldszn_r(17, z1);

            if (z2 < 0) {
                z2 = 0;
            }

            gte_ldszn_r(18, z2);

            if (z3 < 0) {
                z3 = 0;
            }

            gte_ldszn_r(19, z3);

            if (!((z0 != 0 || z1 != 0 || z2 != 0 || z3 != 0) &&
                (z0 < 0x1001 || z1 < 0x1001 || z2 < 0x1001 || z3 < 0x1001))) {
                s->dc = 0;
            } else {
                s->dc = 1;
            }

            if (s->near < s->otz && s->dc == 0) {
                return;
            }

            {
                s32 t = s->otz;
                if (t >= 0) {
                    if (t < 0xFC0) {
                        a = t;
                    } else {
                        a = 0xFBF;
                    }
                } else {
                    a = 0;
                }
            }

            s->otz = a;

            if (s->dc != 0) {
                FogG4 *f = (FogG4 *)prim;
                u8 *next;
                u16 tp;
                s->code = 0x3E;
                tp = s->tpage;
                s->tpage2 = (tp & 0xFF9F) | 0x20;
                gte_ldRGB(-1);
                gte_stszn_r(16, a);
                gte_lddp_n(a);
                a = s->v[0].sxy.w;
                gte_dpcs();
                f->xy0 = a;
                gte_strgbn_mm(22, &f->rgb0);
                gte_stszn_r(17, a);
                gte_lddp_n(a);
                a = s->v[1].sxy.w;
                gte_dpcs();
                f->len = 9;
                f->mode = 0xE1000240;
                ((u8 *)&f->rgb0)[3] = 0x3A;
                f->xy1 = a;
                gte_strgbn_mm(22, &f->rgb1);
                gte_stszn_r(18, a);
                gte_lddp_n(a);
                a = s->v[2].sxy.w;
                gte_dpcs();
                f->xy2 = a;
                gte_strgbn_mm(22, &f->rgb2);
                gte_stszn_r(19, a);
                gte_lddp_n(a);
                a = s->v[3].sxy.w;
                gte_dpcs();
                f->xy3 = a;
                gte_strgbn_mm(22, &f->rgb3);
                {
                    u32 *o = s->ot + s->otz;
                    a = getaddr24(o);
                    next = prim + 0x28;
                    setaddr24(o, (u32)next << 8);
                    a = (a >> 8) | 0x0C000000;
                    *(u32 *)next = a;
                }

                addPrim24(s->ot + s->otz, prim);
                prim = next;
            } else {
                u16 tp = s->tpage;
                s->code = 0x3C;
                s->tpage2 = tp;
                {
                    u32 *o = s->ot + s->otz;
                    a = getaddr24(o);
                    setaddr24(o, (u32)prim << 8);
                    a = (a >> 8) | 0x0C000000;
                    *(u32 *)prim = a;
                }
            }

            {
                u32 x0 = s->v[0].sxy.w;
                u32 x1 = s->v[1].sxy.w;
                u32 x2 = s->v[2].sxy.w;
                u32 x3 = s->v[3].sxy.w;
                PG->xy0 = x0;
                PG->xy1 = x1;
                PG->xy2 = x2;
                PG->xy3 = x3;
            }

            if (s->dc != 0) {
                u32 z;
                u32 i;
                i = s->ci[0];
                gte_stszn_r(16, z);
                gte_ldrgb_m(&COL(i));
                gte_lddp_n(z);
                gte_dpcs();
                i = s->ci[1];
                gte_strgbn_mm(22, &PG->r0);
                gte_stszn_r(17, z);
                gte_ldrgb_m(&COL(i));
                gte_lddp_n(z);
                gte_dpcs();
                i = s->ci[2];
                gte_strgbn_mm(22, &PG->rgb1);
                gte_stszn_r(18, z);
                gte_ldrgb_m(&COL(i));
                gte_lddp_n(z);
                gte_dpcs();
                i = s->ci[3];
                gte_strgbn_mm(22, &PG->rgb2);
                gte_stszn_r(19, z);
                gte_ldrgb_m(&COL(i));
                gte_lddp_n(z);
                gte_dpcs();
                gte_strgbn_mm(22, &PG->rgb3);
                // the original assembler left the jump's delay slot empty here; the fence
                // stops gas filling it, needed for the byte match
                gas_fence();
            } else {
                u32 i0, i1;
                i0 = s->ci[0];
                i1 = s->ci[1];
                a = COL(i0);
                i0 = COL(i1);
                *(u32 *)&PG->r0 = a;
                PG->rgb1 = i0;
                i0 = s->ci[2];
                i1 = s->ci[3];
                a = COL(i0);
                i0 = COL(i1);
                PG->rgb2 = a;
                PG->rgb3 = i0;
            }

            PG->uvc0 = s->uv[0] | (s->clut << 16);
            PG->uvt1 = s->uv[1] | (s->tpage2 << 16);
            PG->uv2 = s->uv[2];
            PG->uv3 = s->uv[3];
            PG->code = s->code;
            prim += 0x34;
            D_800EC414_gamePrim = prim;
            return;
        } else {
            GQuad *q = (GQuad *)0x1F80033C;
            s32 idx;
            s32 lvl;
            u8 *p;
            {
                s32 z0, z1, z2, z3, m, n;
                z0 = s->v[0].z.f.z;
                ld_svzyx_m((ZTrip *)&s->v[1].z, z1, z2, z3);

                if (z1 < z0) {
                    m = z0;
                } else {
                    m = z1;
                }

                if (z2 < m) {
                    n = m;
                } else {
                    n = z2;
                }

                m = n;

                if (z3 < n) {
                    idx = m >> 2;
                } else {
                    idx = z3 >> 2;
                }
            }

            p = prim;
            lvl = 1;
            {
                u32 i0 = s->ci[0];
                u32 w0 = s->v[0].sxy.w;
                u32 w1 = s->v[0].z.w;
                u32 w2 = s->v[1].sxy.w;
                u32 w3 = s->v[1].z.w;
                u32 w4 = s->v[2].sxy.w;
                u32 w5 = s->v[2].z.w;
                u32 w6 = s->v[3].sxy.w;
                u32 w7 = s->v[3].z.w;
                q->v[0].sxy.w = w0;
                q->v[0].z.w = w1;
                q->v[1].sxy.w = w2;
                q->v[1].z.w = w3;
                q->v[2].sxy.w = w4;
                q->v[2].z.w = w5;
                q->v[3].sxy.w = w6;
                q->v[3].z.w = w7;
                {
                    u8 i1 = s->ci[1];
                    u8 i2 = s->ci[2];
                    u8 i3 = s->ci[3];
                    u32 cl = s->clut;
                    u32 k0 = COL(i0);
                    u32 k1 = COL(i1);
                    u32 k2 = COL(i2);
                    u32 u0 = s->uv[0];
                    u32 k3 = COL(i3);
                    q->col[0] = k0;
                    q->t0 = u0 | (cl << 16);
                    q->col[1] = k1;
                    q->col[2] = k2;
                    q->col[3] = k3;
                }
            }

            q->t1 = s->uv[1] | (s->tpage << 16);
            q->code = 0x3C;
            s->depth = lvl;
            {
                u32 *o = s->ot + idx;
                q->t23 = s->uv[2] | (s->uv[3] << 16);
                D_800EC414_gamePrim = Model_SubdivGT4_8001DB94(o, p, q, lvl);
            }

            return;
        }
    }
    case 1: {
        u8 *prim = D_800EC414_gamePrim;

        if (s->d0 < 5000) {
            s32 idx;
            {
                s32 z0, z1, z2;
                s32 mx;
                ld_svzyx_m((ZTrip *)&s->v[0].z, z0, z1, z2);

                if (z1 < z0) {
                    mx = z0;
                } else {
                    mx = z1;
                }

                if (z2 < mx) {
                    idx = mx >> 2;
                } else {
                    idx = z2 >> 2;
                }
            }

            {
                u32 x0 = s->v[0].sxy.w;
                u32 x1 = s->v[1].sxy.w;
                u32 x2 = s->v[2].sxy.w;
                PG->xy0 = x0;
                PG->xy1 = x1;
                PG->xy2 = x2;
            }

            {
                u32 tt = getaddr24(s->ot + idx);
                setaddr24(s->ot + idx, (u32)prim << 8);
                setaddr24(prim, tt);
            }

            {
                u32 c0 = COL(s->ci[0]);
                u32 c1 = COL(s->ci[1]);
                u32 c2 = COL(s->ci[2]);
                *(u32 *)&PG->r0 = c0;
                PG->rgb1 = c1;
                PG->rgb2 = c2;
            }

            PG->uvc0 = s->uv[0] | (s->clut << 16);
            PG->uvt1 = s->uv[1] | (s->tpage << 16);
            {
                u16 u = s->uv[2];
                PG->len = 9;
                PG->code = 0x34;
                PG->uv2 = u;
            }

            prim += 0x28;
            D_800EC414_gamePrim = prim;
            return;
        } else {
            GQuad *q = (GQuad *)0x1F80033C;
            s32 idx;
            s32 lvl;
            s32 za, zb, xa, xb, ya, yb, sx, sy, n, qx, qy;
            u32 a, b, c, i0, i1, i2;
            {
                s32 z0, z1, z2;
                ld_svzyx_m((ZTrip *)&s->v[0].z, z0, z1, z2);

                if (z1 < z0) {
                    idx = z0;
                } else {
                    idx = z1;
                }

                idx = (z2 < idx) ? idx >> 2 : z2 >> 2;
            }

            {
                a = s->v[0].sxy.w;
                c = s->v[2].sxy.w;
                b = s->v[1].sxy.w;
                q->v[0].sxy.w = a;
                i2 = s->ci[1];
                q->v[2].sxy.w = c;
                a = s->v[0].z.w;
                c = s->v[2].z.w;
                q->v[3].sxy.w = b;
                // scalar store: the COLW load below does not depend on it (scheduling priority)
                *(u32 *)&q->col[0] = COL(s->ci[0]);
                za = VH(s->v[0].z.f.z);
                i1 = COLW(i2);
                i0 = COL(s->ci[2]);
                // stored before the z words: the later q->col[3] read is not forwarded by cse, and
                // reload turns it into a copy of i1 (the target's move + in-place and)
                q->col[3] = i1;
                q->v[0].z.w = a;
                q->v[2].z.w = c;
                b = s->v[1].z.w;
                q->v[3].z.w = b;
                q->col[2] = i0;
                q->col[1] = ((q->col[0] & 0xFEFEFEFE) >> 1) + ((q->col[3] & 0xFEFEFEFE) >> 1);
                zb = VH(s->v[1].z.f.z);
            }

            if (za < 0xA4) {
                za = 0xA4;
            }

            if (zb < 0xA4) {
                zb = 0xA4;
            }

            xa = VH(s->v[0].sxy.d.x);
            sx = xa * za;
            xb = VH(s->v[1].sxy.d.x);
            sy = xb * zb;
            ya = VH(s->v[0].sxy.d.y);
            {
                s32 t = ya * za;
                yb = VH(s->v[1].sxy.d.y);
                sx += sy;
                sy = t + yb * zb;
            }

            if (xb < xa) {
                sy += za + zb;
            }

            if (ya < yb) {
                sx += za + zb;
            }

            n = za + zb;
            // quotients in their own variables: sx/sy die at the divides, which ranks sx above q
            qx = sx / n;
            {
                u8 *p = prim;
                qy = sy / n;
                lvl = 1;
                q->v[1].z.f.z = n / 2;
                q->code = 0x3C;
                s->depth = lvl;
                {
                    u32 *o = s->ot + idx;
                    q->t0 = (s->clut << 16) | s->uv[0];
                    q->t1 = (s->tpage << 16) | (((s->uv[0] & 0xFEFE) >> 1) + ((s->uv[1] & 0xFEFE) >> 1));
                    q->t23 = (s->uv[1] << 16) | s->uv[2];
                    q->v[1].sxy.d.x = qx;
                    q->v[1].sxy.d.y = qy;
                    D_800EC414_gamePrim = Model_SubdivGT4_8001DB94(o, p, q, lvl);
                }
            }

            return;
        }
    }
    case 2: {
        u8 *prim = D_800EC414_gamePrim;

        if (s->d1 < -5000) {
            s32 idx;
            {
                s32 z0, z1, z2;
                s32 mx;
                ld_svzyx_m((ZTrip *)&s->v[1].z, z0, z1, z2);

                if (z1 < z0) {
                    mx = z0;
                } else {
                    mx = z1;
                }

                if (z2 < mx) {
                    idx = mx >> 2;
                } else {
                    idx = z2 >> 2;
                }
            }

            {
                u32 x0 = s->v[1].sxy.w;
                u32 x1 = s->v[2].sxy.w;
                u32 x2 = s->v[3].sxy.w;
                PG->xy0 = x0;
                PG->xy1 = x1;
                PG->xy2 = x2;
            }

            {
                u32 tt = getaddr24(s->ot + idx);
                setaddr24(s->ot + idx, (u32)prim << 8);
                setaddr24(prim, tt);
            }

            {
                u32 c0 = COL(s->ci[1]);
                u32 c1 = COL(s->ci[2]);
                u32 c2 = COL(s->ci[3]);
                *(u32 *)&PG->r0 = c0;
                PG->rgb1 = c1;
                PG->rgb2 = c2;
            }

            PG->uvc0 = s->uv[1] | (s->clut << 16);
            PG->uvt1 = s->uv[2] | (s->tpage << 16);
            {
                u16 u = s->uv[3];
                PG->len = 9;
                PG->code = 0x34;
                PG->uv2 = u;
            }

            prim += 0x28;
            D_800EC414_gamePrim = prim;
            return;
        } else {
            GQuad *q = (GQuad *)0x1F80033C;
            s32 idx;
            s32 lvl;
            s32 za, zb, xa, xb, ya, yb, sx, sy, n, qx, qy;
            {
                s32 z0, z1, z2;
                ld_svzyx_m((ZTrip *)&s->v[1].z, z0, z1, z2);

                if (z1 < z0) {
                    idx = z0;
                } else {
                    idx = z1;
                }

                idx = (z2 < idx) ? idx >> 2 : z2 >> 2;
            }

            {
                u32 a, b, c, i0, i1, i2;
                a = s->v[1].sxy.w;
                c = s->v[2].sxy.w;
                b = s->v[3].sxy.w;
                q->v[0].sxy.w = a;
                a = s->v[1].z.w;
                q->v[2].sxy.w = c;
                q->v[3].sxy.w = b;
                // scalar store: the COLW load below does not depend on it (scheduling priority)
                *(u32 *)&q->col[0] = COL(s->ci[1]);
                c = s->v[2].z.w;
                b = s->v[3].z.w;
                za = VH(s->v[1].z.f.z);
                i0 = COLW(s->ci[2]);
                i2 = s->ci[3];
                i1 = COL(i2);
                q->col[2] = i0;
                q->v[0].z.w = a;
                zb = VH(s->v[3].z.f.z);
                q->col[3] = i1;
                q->col[1] = ((q->col[0] & 0xFEFEFEFE) >> 1) + ((q->col[3] & 0xFEFEFEFE) >> 1);
                q->v[2].z.w = c;
                q->v[3].z.w = b;
            }

            if (za < 0xA4) {
                za = 0xA4;
            }

            if (zb < 0xA4) {
                zb = 0xA4;
            }

            xa = VH(s->v[1].sxy.d.x);
            sx = xa * za;
            xb = VH(s->v[3].sxy.d.x);
            sy = xb * zb;
            ya = VH(s->v[1].sxy.d.y);
            {
                s32 t = ya * za;
                yb = VH(s->v[3].sxy.d.y);
                sx += sy;
                sy = t + yb * zb;
            }

            if (xb < xa) {
                sy += za + zb;
            }

            if (ya < yb) {
                sx += za + zb;
            }

            // (u16)za >> 16 is 0 (combine folds it); the extra za reference lifts za above q in
            // global-alloc priority, so za gets t3 and q t4
            n = za + zb + ((u16)za >> 16);
            // quotients in their own variables: sx/sy die at the divides, which ranks sx above q
            qx = sx / n;
            {
                u8 *p = prim;
                qy = sy / n;
                lvl = 1;
                q->v[1].z.f.z = n / 2;
                q->code = 0x3C;
                s->depth = lvl;
                {
                    u32 *o = s->ot + idx;
                    q->t0 = (s->clut << 16) | s->uv[1];
                    q->t1 = (s->tpage << 16) | (((s->uv[1] & 0xFEFE) >> 1) + ((s->uv[3] & 0xFEFE) >> 1));
                    q->t23 = (s->uv[3] << 16) | s->uv[2];
                    q->v[1].sxy.d.x = qx;
                    q->v[1].sxy.d.y = qy;
                    D_800EC414_gamePrim = Model_SubdivGT4_8001DB94(o, p, q, lvl);
                }
            }

            return;
        }
    }
    }

    // Never runs ((u16)mask >> 16 is 0) and is deleted, but the second assignment of s keeps s
    // from being treated as the constant 0x1F800000 (same trick as RoomGrid_Draw_80043AAC): with s known
    // the s16 scratch reads stay lhu/sll/sra and the colour addresses flip their addu operands.
    if ((u16)mask >> 16) {
        s = (Scratch *)mask;
        Model_SubdivGT4_8001DB94((u32 *)s, 0, 0, 0);
    }
}
