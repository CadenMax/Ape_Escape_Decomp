#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 u, v;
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
#define zw zz.w

typedef struct Quad {
    QVert v[4];
    union { CVECTOR rgb; u32 rgbw; } c;
    union { struct { UV uv0; u16 clut; } f; u32 uvc0; } t0;
    union { struct { UV uv1; u16 tpage; } f; u32 uvt1; } t1;
    union { UV uv2; u16 uv2h; } t2;
    union { UV uv3; u16 uv3h; } t3;
    u8 code;
} Quad;
#define rgb c.rgb
#define rgbw c.rgbw
#define uv0 t0.f.uv0
#define clut t0.f.clut
#define uvc0 t0.uvc0
#define uv1 t1.f.uv1
#define tpage t1.f.tpage
#define uvt1 t1.uvt1
#define uv2 t2.uv2
#define uv2h t2.uv2h
#define uv3 t3.uv3
#define uv3h t3.uv3h

typedef struct {
    u8 tag[3];
    u8 len;
    union { u32 w; struct { u8 r, g, b, code; } b; } rc;
    u32 xy0;
    u32 uvc0_;
    u32 xy1;
    u32 uvt1_;
    u32 xy2;
    u16 uv2_;
    u16 pad2;
    u32 xy3;
    u16 uv3_;
    u16 pad3;
} PolyFT4;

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

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

#define s (sp.p)

u8 *Model_SubdivFT4_8001E848(u32 *ot, u8 *prim, Quad *p, s32 depth) {
    SP sp = { (Scratch *)0x1F800000 };
    s32 x0, x1, x2, x3, mn, mx;
    s32 a, b;
    s32 t;
    u32 *o;
    PolyFT4 *q;
    u32 w1;

    *(u32 *)&s->sxy[0] = p->v[0].sxy.w;
    *(u32 *)&s->sxy[1] = p->v[1].sxy.w;
    *(u32 *)&s->sxy[2] = p->v[2].sxy.w;
    gte_ldsxy3c((u32 *)0x1F8003CC);
    gte_nclip();
    *(u32 *)&s->sxy[3] = p->v[3].sxy.w;
    // dead (flow deletes it), but its label survives until combine
    // and starts a new label_tick: the scratch loads below then narrow to lh;
    // needed for the byte match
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
    do { // loop note doubles these refs: x0 outranks x1 in global-alloc

        if (x0 < mn) mn = x0;
    } while (0);

    if (mx < 0 || mn > 0x180) return prim;
    x0 = s->sxy[0].vy;
    x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
    if (x1 < x0) {
        x1 = x0;
        x0 = s->sxy[1].vy;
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
    gte_stopz(&s->opz);

    if (depth == 0) {
        t = (p->v[0].zz.f.z >> 4) + (p->v[1].zz.f.z >> 4) + (p->v[2].zz.f.z >> 4) + (p->v[3].zz.f.z >> 4);
        if (t >= 0) {
            if (t < 0xFC1) {
                x3 = t;
            } else {
                x3 = 0xFC0;
            }
        } else {
            x3 = 0;
        }

        t = x3;
        o = ot;
        if (!(s->emitFlags & 1)) o = ot + t;
        addp(o, prim);
        q = (PolyFT4 *)prim;
        mn = p->v[0].sxy.w;
        w1 = p->v[1].sxy.w;
        q->xy0 = mn;
        q->xy1 = w1;
        mn = p->v[2].sxy.w;
        w1 = p->v[3].sxy.w;
        q->xy2 = mn;
        q->xy3 = w1;
        mn = p->rgbw;
        w1 = p->uvc0;
        q->rc.w = mn;
        q->uvc0_ = w1;
        mn = p->uvt1;
        w1 = p->uv2h;
        q->uvt1_ = mn;
        mn = p->uv3h;
        q->uv2_ = w1;
        q->len = 9;
        q->uv3_ = mn;
        q->rc.b.code = p->code;
        prim += 0x28;
    } else {
    p[1].v[0].sxy.w = p->v[0].sxy.w;
    p[1].v[0].zw = p->v[0].zw;
    p[1].rgb = p->rgb;
    p[1].uvc0 = p->uvc0;
    p[1].tpage = p->tpage;
    a = p->v[0].zz.f.z;
    b = p->v[1].zz.f.z;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[1].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[1].sxy.d.y * b;
        if (p->v[1].sxy.d.x < p->v[0].sxy.d.x) Y += a + b;

        if (p->v[0].sxy.d.y < p->v[1].sxy.d.y) X += a + b;
        p[1].v[1].sxy.d.x = X / (a + b);
        p[1].v[1].sxy.d.y = Y / (a + b);
    }

    p[1].v[1].zz.f.z = (a + b) / 2;
    p[1].uv1.u = (p->uv0.u + p->uv1.u) >> 1;
    p[1].uv1.v = (p->uv0.v + p->uv1.v) >> 1;
    b = p->v[2].zz.f.z;
    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[2].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[2].sxy.d.y * b;
        if (p->v[0].sxy.d.x < p->v[2].sxy.d.x) Y += a + b;

        if (p->v[2].sxy.d.y < p->v[0].sxy.d.y) X += a + b;
        p[1].v[2].sxy.d.x = X / (a + b);
        p[1].v[2].sxy.d.y = Y / (a + b);
    }

    p[1].v[2].zz.f.z = (a + b) / 2;
    p[1].uv2.u = (p->uv0.u + p->uv2.u) >> 1;
    p[1].uv2.v = (p->uv0.v + p->uv2.v) >> 1;
    a = p->v[1].zz.f.z;
    if (a < 0xA4) a = 0xA4;
    p[1].v[3].sxy.d.x = (p->v[1].sxy.d.x * a + p->v[2].sxy.d.x * b) / (a + b);
    p[1].v[3].sxy.d.y = (p->v[1].sxy.d.y * a + p->v[2].sxy.d.y * b) / (a + b);
    p[1].v[3].zz.f.z = (a + b) / 2;
    p[1].uv3.u = (p->uv1.u + p->uv2.u) >> 1;
    p[1].uv3.v = (p->uv1.v + p->uv2.v) >> 1;
    p[1].code = p->code;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[1].zz.f.z;
    b = p->v[3].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[0].sxy.w = p[1].v[1].sxy.w;
    p[1].v[0].zw = p[1].v[1].zw;
    p[1].uv0.u = p[1].uv1.u;
    p[1].uv0.v = p[1].uv1.v;
    p[1].v[1].sxy.w = p->v[1].sxy.w;
    p[1].v[1].zw = p->v[1].zw;
    p[1].uv1.u = p->uv1.u;
    p[1].uv1.v = p->uv1.v;
    p[1].v[2].sxy.w = p[1].v[3].sxy.w;
    p[1].v[2].zw = p[1].v[3].zw;
    p[1].uv2.u = p[1].uv3.u;
    p[1].uv2.v = p[1].uv3.v;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[1].sxy.d.x * a + p->v[3].sxy.d.x * b;
        Y = p->v[1].sxy.d.y * a + p->v[3].sxy.d.y * b;
        if (p->v[3].sxy.d.x < p->v[1].sxy.d.x) Y += a + b;

        if (p->v[1].sxy.d.y < p->v[3].sxy.d.y) X += a + b;
        p[1].v[3].sxy.d.x = X / (a + b);
        p[1].v[3].sxy.d.y = Y / (a + b);
    }

    p[1].v[3].zz.f.z = (a + b) / 2;
    p[1].uv3.u = (p->uv1.u + p->uv3.u) >> 1;
    p[1].uv3.v = (p->uv1.v + p->uv3.v) >> 1;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[2].zz.f.z;
    b = p->v[3].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[0].sxy.w = p[1].v[2].sxy.w;
    p[1].v[0].zw = p[1].v[2].zw;
    p[1].uv0.u = p[1].uv2.u;
    p[1].uv0.v = p[1].uv2.v;
    p[1].v[1].sxy.w = p[1].v[3].sxy.w;
    p[1].v[1].zw = p[1].v[3].zw;
    p[1].uv1.u = p[1].uv3.u;
    p[1].uv1.v = p[1].uv3.v;

    if (a < 0xA4) a = 0xA4;

    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[2].sxy.d.x * a + p->v[3].sxy.d.x * b;
        Y = p->v[2].sxy.d.y * a + p->v[3].sxy.d.y * b;
        if (p->v[2].sxy.d.x < p->v[3].sxy.d.x) Y += a + b;

        if (p->v[3].sxy.d.y < p->v[2].sxy.d.y) X += a + b;
        p[1].v[2].sxy.d.x = X / (a + b);
        p[1].v[2].sxy.d.y = Y / (a + b);
    }

    p[1].v[2].zz.f.z = (a + b) / 2;
    p[1].uv2.u = (p->uv2.u + p->uv3.u) >> 1;
    p[1].uv2.v = (p->uv2.v + p->uv3.v) >> 1;
    p[1].v[3].sxy.w = p->v[3].sxy.w;
    p[1].v[3].zw = p->v[3].zw;
    p[1].uv3.u = p->uv3.u;
    p[1].uv3.v = p->uv3.v;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);

    a = p->v[0].zz.f.z;
    p[1].clut = p->clut;
    p[1].tpage = p->tpage;
    p[1].v[1].sxy.w = p[1].v[0].sxy.w;
    p[1].v[1].zw = p[1].v[0].zw;
    p[1].uv1.u = p[1].uv0.u;
    p[1].uv1.v = p[1].uv0.v;
    p[1].v[3].sxy.w = p[1].v[2].sxy.w;
    p[1].v[3].zw = p[1].v[2].zw;
    p[1].uv3.u = p[1].uv2.u;
    p[1].uv3.v = p[1].uv2.v;
    p[1].v[2].sxy.w = p->v[2].sxy.w;
    p[1].v[2].zw = p->v[2].zw;
    p[1].uv2.u = p->uv2.u;
    p[1].uv2.v = p->uv2.v;

    if (a < 0xA4) a = 0xA4;
    b = p->v[2].zz.f.z;
    if (b < 0xA4) b = 0xA4;
    {
        s32 X, Y;
        X = p->v[0].sxy.d.x * a + p->v[2].sxy.d.x * b;
        Y = p->v[0].sxy.d.y * a + p->v[2].sxy.d.y * b;
        if (p->v[0].sxy.d.x < p->v[2].sxy.d.x) Y += a + b;

        if (p->v[2].sxy.d.y < p->v[0].sxy.d.y) X += a + b;
        p[1].v[0].sxy.d.x = X / (a + b);
        p[1].v[0].sxy.d.y = Y / (a + b);
    }

    p[1].v[0].zz.f.z = (a + b) / 2;
    p[1].uv0.u = (p->uv0.u + p->uv2.u) >> 1;
    p[1].uv0.v = (p->uv0.v + p->uv2.v) >> 1;
    prim = Model_SubdivFT4_8001E848(ot, prim, p + 1, depth - 1);
    }

    return prim;
}
