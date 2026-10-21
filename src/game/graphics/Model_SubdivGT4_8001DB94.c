#include "ctx.h"
#include "tag24.h"

typedef union {
    struct { u8 u, v; } c;
    u16 h;
} UV;

typedef struct {
    union {
        u32 w;
        struct { s16 x, y; } d;
    } sxy;

    union {
        u32 w;
        struct { s16 z, pad; } f;
    } zz;
} QVert;

typedef struct {
    QVert v[4];
    u32 col[4];
    union { struct { UV uv; u16 clut; } f; u32 w; } t0;
    union { struct { UV uv; u16 tpage; } f; u32 w; } t1;
    union { UV uv; u16 h; } t2;
    union { UV uv; u16 h; } t3;
    u8 code;
} GQuad;

typedef struct {
    u8 tag[3];
    u8 len;
    union { u32 w; struct { u8 r, g, b, code; } b; } rc0;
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

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    u16 idx[4];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

typedef union { Scratch *p; u32 i; } SP;

// GTE macros from include/gte_extra.h: gte_ldsxy3_m (SXY0-2 loaded from three memory operands), gte_stsxy3_nmm
// (SXY0-2 stored with the load->store hazard nop in front), and gte_ldL11L12 / gte_ldL31L32, the light-matrix rows
// (ctc2 $8 / $11) that this midpoint code borrows for mvmva sums.

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

#define s (sp.p)
#define CAVG(a, b) ((((a) & 0xFEFEFEFE) >> 1) + (((b) & 0xFEFEFEFE) >> 1))

u8 *Model_SubdivGT4_8001DB94(u32 *ot, u8 *prim, GQuad *p, s32 depth) {
    SP sp = { (Scratch *)0x1F800000 };
    s32 x0, x1, x2, x3, mn, mx;
    s32 a, b;
    s32 t;
    u32 pk; // function-scope pack temp: global pseudo, so the andi/sll locals swap regs
    u32 *o;
    PolyGT4 *q;
    u32 w0, w1, w2, w3;

    gte_ldsxy3_m(&p->v[0].sxy.w, &p->v[1].sxy.w, &p->v[2].sxy.w);
    gte_stsxy3_nmm(&s->sxy[0], &s->sxy[1], &s->sxy[2]);
    *(u32 *)&s->sxy[3] = p->v[3].sxy.w;
    gte_nclip_b();
    // dead store: any conditional here works (its label gives combine a new label_tick, so the
    // sxy loads below stay lh); needed for the byte match
    if (prim) x0 = 0;
    x0 = s->sxy[0].vx;
    x1 = *(s32 *)&s->sxy[0].vy >> 16;
    if (x1 < x0) {
        x1 = x0;
        x0 = s->sxy[1].vx;
    }

    x2 = s->sxy[2].vx;
    x3 = *(s32 *)&s->sxy[2].vy >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vx;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    // do/while(0) here and below: loop notes shift register allocation (scratch base a3, x0 a2); needed for the byte match
    do {
        if (x0 < mn) mn = x0;
    } while (0);

    if (mx < 0 || mn > 0x180) return prim;
    x0 = s->sxy[0].vy;
    x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
    if (x1 < x0) {
        x1 = x0;

        do {
            x0 = s->sxy[1].vy;
        } while (0);
    }

    x2 = s->sxy[2].vy;
    x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
    if (x3 < x2) {
        x3 = x2;
        x2 = s->sxy[3].vy;
    }

    mx = x3;
    if (mx < x1) mx = x1;
    mn = x2;
    if (x0 < mn) mn = x0;
    if (mx < 0 || mn > 0x100) return prim;
    gte_stopz_m(&s->opz);

    if (depth == 0) {
        t = (p->v[0].zz.f.z >> 4) + (p->v[1].zz.f.z >> 4) + (p->v[2].zz.f.z >> 4) + (p->v[3].zz.f.z >> 4);
        if (t < 0x1C) return prim;

        if (t >= 0xFC1) t = 0xFC0;
        o = ot;
        if (!(s->emitFlags & 1)) o = ot + t;
        addp(o, prim);
        q = (PolyGT4 *)prim;
        w3 = p->v[3].sxy.w;
        gte_stsxy3_mm(&q->xy0, &q->xy1, &q->xy2);
        q->xy3 = w3;
        w0 = p->col[0];
        w1 = p->col[1];
        w2 = p->col[2];
        w3 = p->col[3];
        q->rc0.w = w0;
        q->rgb1 = w1;
        q->rgb2 = w2;
        q->rgb3 = w3;
        w0 = p->t0.w;
        w1 = p->t1.w;
        w2 = p->t2.h;
        w3 = p->t3.h;
        q->len = 0xC;
        q->uvc0 = w0;
        q->uvt1 = w1;
        q->uv2 = w2;
        q->uv3 = w3;
        q->rc0.b.code = p->code;
        prim += 0x34;
    } else {
        p[1].v[0].sxy.w = p->v[0].sxy.w;
        p[1].v[0].zz.w = p->v[0].zz.w;
        p[1].col[0] = p->col[0];
        p[1].t0.w = p->t0.w;
        p[1].t1.f.tpage = p->t1.f.tpage;
        a = p->v[0].zz.f.z;
        b = p->v[1].zz.f.z;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0); // reload puts the 0 in a spill reg the ternary inherits
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[1].sxy.d.x;
            gte_ldL11L12((c0 & 0xFFFF) | (c1 << 16));
            c0 = (c1 < c0) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[1].sxy.d.y;
            gte_ldL31L32((d0 & 0xFFFF) | (d1 << 16));
            d0 = (d0 < d1) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[1] = CAVG(p->col[0], p->col[1]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[1].sxy.d.x = (X + d0) / (a + b);
            p[1].v[1].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[1].zz.f.z = (a + b) / 2;
        }

        b = p->v[2].zz.f.z;
        p[1].t1.f.uv.c.v = (p->t0.f.uv.c.v + p->t1.f.uv.c.v) >> 1;
        p[1].t1.f.uv.c.u = (p->t0.f.uv.c.u + p->t1.f.uv.c.u) >> 1;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[2].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[2].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[2] = CAVG(p->col[0], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[2].sxy.d.x = (X + d0) / (a + b);
            p[1].v[2].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[2].zz.f.z = (a + b) / 2;
        }

        a = p->v[1].zz.f.z;
        p[1].t2.uv.c.u = (p->t0.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t2.uv.c.v = (p->t0.f.uv.c.v + p->t2.uv.c.v) >> 1;

        if (a < 0xA4) a = 0xA4;
        {
            s32 X, Y;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            gte_ldL11L12((p->v[1].sxy.d.x & 0xFFFF) | (p->v[2].sxy.d.x << 16));
            gte_ldL31L32((p->v[1].sxy.d.y & 0xFFFF) | (p->v[2].sxy.d.y << 16));
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[3] = CAVG(p->col[1], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[3].sxy.d.x = X / (a + b);
            p[1].v[3].sxy.d.y = Y / (a + b);
            p[1].v[3].zz.f.z = (a + b) / 2;
        }

        p[1].t3.uv.c.u = (p->t1.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t3.uv.c.v = (p->t1.f.uv.c.v + p->t2.uv.c.v) >> 1;
        p[1].code = p->code;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[1].zz.f.z;
        b = p->v[3].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[0].sxy.w = p[1].v[1].sxy.w;
        p[1].v[0].zz.w = p[1].v[1].zz.w;
        p[1].col[0] = p[1].col[1];
        p[1].t0.f.uv.h = p[1].t1.f.uv.h;
        p[1].v[1].sxy.w = p->v[1].sxy.w;
        p[1].v[1].zz.w = p->v[1].zz.w;
        p[1].col[1] = p->col[1];
        p[1].t1.f.uv.h = p->t1.f.uv.h;
        p[1].v[2].sxy.w = p[1].v[3].sxy.w;
        p[1].v[2].zz.w = p[1].v[3].zz.w;
        p[1].col[2] = p[1].col[3];
        p[1].t2.uv.h = p[1].t3.uv.h;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[1].sxy.d.x;
            c1 = p->v[3].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c1 < c0) ? a + b : 0;
            d0 = p->v[1].sxy.d.y;
            d1 = p->v[3].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d0 < d1) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[3] = CAVG(p->col[1], p->col[3]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[3].sxy.d.x = (X + d0) / (a + b);
            p[1].v[3].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[3].zz.f.z = (a + b) / 2;
        }

        p[1].t3.uv.c.u = (p->t1.f.uv.c.u + p->t3.uv.c.u) >> 1;
        p[1].t3.uv.c.v = (p->t1.f.uv.c.v + p->t3.uv.c.v) >> 1;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[2].zz.f.z;
        b = p->v[3].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[0].sxy.w = p[1].v[2].sxy.w;
        p[1].v[0].zz.w = p[1].v[2].zz.w;
        p[1].col[0] = p[1].col[2];
        p[1].t0.f.uv.h = p[1].t2.uv.h;
        p[1].v[1].sxy.w = p[1].v[3].sxy.w;
        p[1].v[1].zz.w = p[1].v[3].zz.w;
        p[1].col[1] = p[1].col[3];
        p[1].t1.f.uv.h = p[1].t3.uv.h;

        if (a < 0xA4) a = 0xA4;

        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[2].sxy.d.x;
            c1 = p->v[3].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[2].sxy.d.y;
            d1 = p->v[3].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[2] = CAVG(p->col[2], p->col[3]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[2].sxy.d.x = (X + d0) / (a + b);
            p[1].v[2].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[2].zz.f.z = (a + b) / 2;
        }

        p[1].t2.uv.c.u = (p->t2.uv.c.u + p->t3.uv.c.u) >> 1;
        p[1].t2.uv.c.v = (p->t2.uv.c.v + p->t3.uv.c.v) >> 1;
        p[1].v[3].sxy.w = p->v[3].sxy.w;
        p[1].v[3].zz.w = p->v[3].zz.w;
        p[1].col[3] = p->col[3];
        p[1].t3.h = p->t3.h;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);

        a = p->v[0].zz.f.z;
        p[1].t0.f.clut = p->t0.f.clut;
        p[1].t1.f.tpage = p->t1.f.tpage;
        p[1].v[1].sxy.w = p[1].v[0].sxy.w;
        p[1].v[1].zz.w = p[1].v[0].zz.w;
        p[1].col[1] = p[1].col[0];
        p[1].t1.f.uv.h = p[1].t0.f.uv.h;
        p[1].v[3].sxy.w = p[1].v[2].sxy.w;
        p[1].v[3].zz.w = p[1].v[2].zz.w;
        p[1].col[3] = p[1].col[2];
        p[1].t3.uv.h = p[1].t2.uv.h;
        p[1].v[2].sxy.w = p->v[2].sxy.w;
        p[1].v[2].zz.w = p->v[2].zz.w;
        p[1].col[2] = p->col[2];
        p[1].t2.uv.h = p->t2.uv.h;

        if (a < 0xA4) a = 0xA4;
        b = p->v[2].zz.f.z;
        if (b < 0xA4) b = 0xA4;
        {
            s32 X, Y, c0, c1, d0, d1;
            gte_ldir1(a);
            gte_ldir2(b);
            gte_ldir3(0);
            c0 = p->v[0].sxy.d.x;
            c1 = p->v[2].sxy.d.x;
            pk = (c0 & 0xFFFF) | (c1 << 16);
            gte_ldL11L12(pk);
            c0 = (c0 < c1) ? a + b : 0;
            d0 = p->v[0].sxy.d.y;
            d1 = p->v[2].sxy.d.y;
            pk = (d0 & 0xFFFF) | (d1 << 16);
            gte_ldL31L32(pk);
            d0 = (d1 < d0) ? a + b : 0;
            gte_mvmva(0, 1, 3, 3, 1);
            p[1].col[0] = CAVG(p->col[0], p->col[2]);
            gte_ReadMac1(X);
            gte_ReadMac3(Y);
            p[1].v[0].sxy.d.x = (X + d0) / (a + b);
            p[1].v[0].sxy.d.y = (Y + c0) / (a + b);
            p[1].v[0].zz.f.z = (a + b) / 2;
        }

        p[1].t0.f.uv.c.u = (p->t0.f.uv.c.u + p->t2.uv.c.u) >> 1;
        p[1].t0.f.uv.c.v = (p->t0.f.uv.c.v + p->t2.uv.c.v) >> 1;
        prim = Model_SubdivGT4_8001DB94(ot, prim, p + 1, depth - 1);
    }

    return prim;
}
