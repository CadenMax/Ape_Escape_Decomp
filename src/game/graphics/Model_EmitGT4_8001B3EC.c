#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 sxy;
    union {
        s32 sz;
        struct { u16 z, pad; } h;
    } z;
} Vert;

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

typedef struct GQuad {
    QVert v[4];
    u32 col[4];
    u32 uvc0;
    u32 uvt1;
    u32 uv23;
    u8 code;
} GQuad;

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 clip;
    u16 tpage;
} Scratch;

extern u8 *D_800EC414_gamePrim;
extern u8 *Model_SubdivGT4_8001DB94(u32 *ot, u8 *prim, GQuad *p, s32 depth);

typedef union { Scratch *p; u32 i; } SP;

#define addp(o, p) { \
    u32 _t = getaddr24(o); \
    setaddr24m(o, (u32)(p) << 8); \
    setaddr24m(p, _t); \
}

#define s (sp.p)
#define WK w
#define COL(k) ((CVECTOR *)((s->ci[k] << 2) + (u32)s))
u8 *Model_EmitGT4_8001B3EC(u32 *ot, u8 *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    GQuad *w;
    u32 w0, w1;
    u32 a, b;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z0, z1, z2, z3, nr;
    s32 i0, i1;
    s32 depth;
    u32 o0, o1, o2;
    u32 t;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        w0 = w1 & 0xFFFF;
        a = v[a].sxy;
        b = v[b].sxy;
        gte_ldsxy01r(a, b);
        *(u32 *)&s->idx[2] = w1;
        w1 = w1 >> 16;
        w0 = v[w0].sxy;
        w1 = v[w1].sxy;
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        gte_ldsxy2r(w0);
        *(u32 *)&s->sxy[2] = w0;
        *(u32 *)&s->sxy[3] = w1;
        gte_nclip_b();
        // do/while(0) around the screen-bounds test: changes scheduling of the tests; needed for the byte match
        // (its two off-screen tests leave it with goto skip, since continue would only end the do/while(0))
        do {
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
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
        gte_stopz_m(&s->opz);
        gte_ldsxy0_m(&s->sxy[3]);
        gte_nclip();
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
        if (mx < 0 || mn > 0x100) goto skip;
        } while (0);

        {
        u32 r0, r1;
        r0 = *(u32 *)p;
        r1 = *(u16 *)(p + 0x12);
        *(u32 *)s->w0 = r0;
        s->tpage = r1;
        }

        gte_stopz_m(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].z.sz);
        gte_ldsz1_m(&v[i1].z.sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].z.sz);
        gte_ldsz3_m(&v[i1].z.sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) { p += 0x1C; continue; }
        nr = s->fogStart << 2;
        gte_ReadSZ4r(z0, z1, z2, z3);
        z0 = (z0 - nr) << 2;
        z1 = (z1 - nr) << 2;
        z2 = (z2 - nr) << 2;
        z3 = (z3 - nr) << 2;

        if (z0 < 0) z0 = 0;
        gte_ldszn_r(16, z0);

        if (z1 < 0) z1 = 0;
        gte_ldszn_r(17, z1);

        if (z2 < 0) z2 = 0;
        gte_ldszn_r(18, z2);

        if (z3 < 0) z3 = 0;
        gte_ldszn_r(19, z3);

        if (!(z0 != 0 || z1 != 0 || z2 != 0 || z3 != 0)
            || !(z0 < 0x1001 || z1 < 0x1001 || z2 < 0x1001 || z3 < 0x1001)
            || (s->emitFlags & 1)) {
            s->clip = 0;
        } else if (s->emitFlags & 4) {
            s->clip = 1;
        } else if (s->w0[3] & 2) {
            s->clip = 1;
        } else if (s->w0[2] != 0) {
            s->clip = 3;
        } else {
            s->clip = 1;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && !s->clip) { p += 0x1C; continue; }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        *(u32 *)s->ci = *(u32 *)(p + 0x18);

        if (s->opz > 0) {
            if (s->opz2 < 0) {
                if (s->clip) {
                    if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                        s->w0[3] |= 2;
                        if (s->w0[2]) {
                            s->tpage = (s->tpage & 0xFF9F) | 0x20;
                        } else {
                            s->tpage &= 0xFF9F;
                        }
                    }

                    {
                        u32 c; u32 ta0, ta1, ta2, ta3; u32 tb0, tb1, tb2, tb3; u32 tc0, tc1, tc2, tc3; s32 zz;
                        c = s->ci[0];
                        gte_stszn_r(16, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        // nested do/while(0): sched1 barrier, keeps this load ahead of the sxy[0] load; needed for the byte match
                        do { do { ta0 = *(u32 *)(p + 0xC); } while (0); } while (0);
                        tb0 = *(u32 *)&s->sxy[0];
                        gte_nop();
                        gte_dpcs_b();
                        tb3 = s->uvOffset;
                        c = s->ci[1];
                        *(u32 *)(prim + 0xC) = ta0 + tb3 + (s->clutOffset << 16);
                        *(u32 *)(prim + 8) = tb0;
                        gte_strgb_m(prim + 4);
                        gte_stszn_r(17, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        ta1 = *(u16 *)(p + 0x10);
                        tb1 = s->uvOffset;
                        gte_nop();
                        gte_dpcs_b();
                        c = s->ci[2];
                        *(u32 *)(prim + 0x18) = (ta1 + tb1) | (s->tpage << 16);
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        gte_lddp_n(zz);
                        ta2 = *(u32 *)(p + 0x14);
                        tb2 = s->uvOffset;
                        gte_nop();
                        gte_dpcs_b();
                        c = s->ci[3];
                        tc2 = ta2 >> 16;
                        ta2 = ta2 & 0xFFFF;
                        *(u16 *)(prim + 0x24) = ta2 + tb2;
                        *(u16 *)(prim + 0x30) = tc2 + tb2;
                        gte_strgb_m(prim + 0x1C);
                        gte_stszn_r(19, zz);
                        gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                        prim[3] = 0xC;
                        gte_lddp(zz);
                        prim[7] = s->w0[3];
                        gte_dpcs_b();
                    }

                    addp(ot + s->otz, prim);
                    gte_strgb_m(prim + 0x28);
                    gte_stsxy_mm(12, prim + 0x2C);
                    gte_stsxy_mm(13, prim + 0x14);
                    gte_stsxy_mm(14, prim + 0x20);
                    prim += 0x34;

                    if (!(s->clip & 2)) { p += 0x1C; continue; }
                    {
                        s32 zz; u32 q1;
                        gte_ldRGB(-1);
                        gte_stszn_r(16, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[0];
                        q1 = *(u32 *)&s->sxy[1];
                        gte_nop();
                        gte_dpcs_b();
                        *(u32 *)(prim + 0xC) = zz;
                        *(u32 *)(prim + 0x14) = q1;
                        gte_strgb_m(prim + 8);
                        gte_stszn_r(17, zz);
                        gte_lddp_n(zz);
                        zz = *(u32 *)&s->sxy[2];
                        q1 = *(u32 *)&s->sxy[3];
                        gte_nop();
                        gte_dpcs_b();
                        *(u32 *)(prim + 4) = 0xE1000240;
                        prim[3] = 9;
                        prim[0xB] = 0x3A;
                        *(u32 *)(prim + 0x1C) = zz;
                        *(u32 *)(prim + 0x24) = q1;
                        gte_strgb_m(prim + 0x10);
                        gte_stszn_r(18, zz);
                        gte_lddp_n(zz);
                        gte_dpcs();
                        gte_strgb_m(prim + 0x18);
                        gte_stszn_r(19, zz);
                        gte_lddp_n(zz);
                        gte_dpcs();
                    }

                    addp(ot + s->otz, prim);
                    gte_strgb_m(prim + 0x20);
                    prim += 0x28;
                    { p += 0x1C; continue; }
                }

                if (s->opz - s->opz2 < 0x1388 || (s->w0[3] & 2) || (s->emitFlags & 2)) {
                    {
u32 k0,k1; u32 ca, cb;
k0 = s->ci[0]; k1 = s->ci[1];
ca = *(u32 *)((k0<<2)+(u32)s);
cb = *(u32 *)((k1<<2)+(u32)s);
*(u32 *)(prim + 4) = ca;
*(u32 *)(prim + 0x10) = cb;
k0 = s->ci[2]; k1 = s->ci[3];
ca = *(u32 *)((k0<<2)+(u32)s);
cb = *(u32 *)((k1<<2)+(u32)s);
*(u32 *)(prim + 0x1C) = ca;
*(u32 *)(prim + 0x28) = cb;
                    }

                    {
                        u32 uo, c0, c1, xy;
                        uo = s->uvOffset;
                        c0 = *(u32 *)(p + 0xC) + uo + (s->clutOffset << 16);
                        xy = *(u32 *)&s->sxy[0];
                        c1 = (*(u16 *)(p + 0x10) + uo) | (s->tpage << 16);
                        *(u32 *)(prim + 0xC) = c0;
                        *(u32 *)(prim + 0x18) = c1;
                        *(u32 *)(prim + 8) = xy;
                    }

                    {
                        u32 uo, uv;
                        uo = s->uvOffset;
                        uv = *(u32 *)(p + 0x14);
                        gte_stsxy_mm(12, prim + 0x2C);
                        gte_stsxy_mm(13, prim + 0x14);
                        gte_stsxy_mm(14, prim + 0x20);
                        // do/while(0): sched1 barrier around the prim + 0x30 / code stores; needed for the byte match
                        do {
                        *(u16 *)(prim + 0x30) = (uv >> 16) + uo;
                        prim[3] = 0xC;
                        } while (0);

                        *(u16 *)(prim + 0x24) = uv + uo;
                    }

                    prim[7] = s->w0[3];
                    o0 = (u32)ot;
                    if (!(s->emitFlags & 1)) o0 = (u32)ot + (s->otz << 2);
                    addp((u32 *)o0, prim);
                    prim += 0x34;
                    { p += 0x1C; continue; }
                }

                    w = (GQuad *)(sp.i | 0x280);
                    {
                    s32 za, zd, zb;
                    u32 ca, cb;
                    u32 k0, k1;
                    u32 *pa, *pb;
                    u16 *zp;
                    u32 ka, kb;
                    u32 x2, x3;
                    s32 off;
                    s32 z2;
                    k0 = s->ci[0];
                    k1 = s->ci[1];
                    x2 = s->idx[2];
                    // empty do/while: scheduling barrier between the loads and the address math
                    do {} while (0);
                    // corner 2/3 z: vertex index (s16) * 8 as a byte offset into v, +4 = z
                    ka = k0 << 2;
                    kb = k1 << 2;
                    off = (s32)(x2 << 16) >> 13;
                    zp = (u16 *)(off + (u32)v + 4);
                    pa = (u32 *)(ka + (u32)s);
                    pb = (u32 *)(kb + (u32)s);
                    // do/while(0) wrappers: scheduling barriers
                    do { k0 = s->ci[2]; } while (0);
                    z2 = *zp;
                    x3 = s->idx[3];
                    do { k1 = s->ci[3]; } while (0);
                    zp = (u16 *)(((s32)(x3 << 16) >> 13) + (u32)v + 4);
                    WK->v[2].zz.f.z = z2;
                    zb = *zp;
                    WK->v[3].zz.f.z = zb;
                    ca = *pa;
                    cb = *pb;
                    WK->col[0] = ca;
                    ca = *(u32 *)((k0 << 2) + (u32)s);
                    WK->col[1] = cb;
                    i0 = (s16)s->idx[0];
                    cb = *(u32 *)((k1 << 2) + (u32)s);
                    za = v[i0].z.h.z;
                    i1 = (s16)s->idx[1];
                    WK->v[0].zz.f.z = za;
                    {
                        u32 q2, q3, q0, q1;
                        q2 = *(u32 *)&s->sxy[2];
                        q3 = *(u32 *)&s->sxy[3];
                        q0 = *(u32 *)&s->sxy[0];
                        q1 = *(u32 *)&s->sxy[1];
                        zd = v[i1].z.h.z;
                        WK->col[2] = ca;
                        WK->col[3] = cb;
                        WK->v[2].sxy.w = q2;
                        WK->v[3].sxy.w = q3;
                        WK->v[0].sxy.w = q0;
                        WK->v[1].sxy.w = q1;
                        WK->v[1].zz.f.z = zd;
                    }
                    }

                    WK->uvc0 = *(u32 *)(p + 0xC);
                    WK->uvt1 = *(u32 *)(p + 0x10);
                    depth = 1;
                    {
                    s32 oz;
                    t = *(u32 *)(p + 0x14);
                    oz = s->opz;
                    WK->code = s->w0[3];
                    WK->uv23 = t;

                    if (oz >= 0x4E21) depth = 2;
                    }

                    prim = Model_SubdivGT4_8001DB94(ot, prim, (GQuad *)0x1F800280, depth);
                    { p += 0x1C; continue; }
            }

            if (s->clip) {
                if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                    s->w0[3] |= 2;
                    if (s->w0[2]) {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    } else {
                        s->tpage &= 0xFF9F;
                    }
                }

                {
                    s32 zz; u32 ta, tb, tc, c; u32 a1_, b1_, c1_; u32 a3_, c3_;
                    c = s->ci[0];
                    gte_stszn_r(16, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    gte_lddp_n(zz);
                    a1_ = *(u32 *)&s->sxy[0];
                    b1_ = *(u32 *)&s->sxy[1];
                    gte_nop();
                    gte_dpcs_b();
                    c = s->ci[1];
                    c1_ = *(u32 *)&s->sxy[2];
                    *(u32 *)(prim + 8) = a1_;
                    *(u32 *)(prim + 0x14) = b1_;
                    *(u32 *)(prim + 0x20) = c1_;
                    gte_strgb_m(prim + 4);
                    gte_stszn_r(17, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    prim[3] = 9;
                    gte_lddp(zz);
                    ta = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
                    gte_dpcs_b();
                    ta += s->uvOffset;
                    c = s->ci[2];
                    *(u32 *)(prim + 0xC) = ta;
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                    gte_lddp_n(zz);
                    a3_ = *(u16 *)(p + 0x10);
                    c = s->uvOffset;
                    gte_nop();
                    gte_dpcs_b();
                    a3_ = a3_ | (s->tpage << 16);
                    o2 = *(u16 *)(p + 0x14);
                    a3_ += c;
                    o2 += c;
                    *(u32 *)(prim + 0x18) = a3_;
                    *(u16 *)(prim + 0x24) = o2;
                    gte_strgb_m(prim + 0x1C);
                }

                prim[7] = s->w0[3] ^ 8;
                addp(ot + s->otz, prim);
                prim += 0x28;

                if (!(s->clip & 2)) { p += 0x1C; continue; }
                {
                    s32 zz; u32 q1, q2;
                    gte_ldRGB(-1);
                    gte_stszn_r(16, zz);
                    gte_lddp_n(zz);
                    zz = *(u32 *)&s->sxy[0];
                    q1 = *(u32 *)&s->sxy[1];
                    gte_nop();
                    gte_dpcs_b();
                    q2 = *(u32 *)&s->sxy[2];
                    *(u32 *)(prim + 0xC) = zz;
                    *(u32 *)(prim + 0x14) = q1;
                    *(u32 *)(prim + 0x1C) = q2;
                    gte_strgb_m(prim + 8);
                    gte_stszn_r(17, zz);
                    gte_lddp_n(zz);
                    gte_dpcs();
                    prim[3] = 7;
                    *(u32 *)(prim + 4) = 0xE1000240;
                    prim[0xB] = 0x32;
                    gte_strgb_m(prim + 0x10);
                    gte_stszn_r(18, zz);
                    gte_lddp_n(zz);
                    gte_dpcs();
                }

                addp(ot + s->otz, prim);
                gte_strgb_m(prim + 0x18);
                prim += 0x20;
                { p += 0x1C; continue; }
            }

            {
                u32 k0, k1, k2; u32 ca, cb;
                k0 = s->ci[0];
                k1 = s->ci[1];
                ca = *(u32 *)((k0 << 2) + (u32)s);
                k2 = s->ci[2];
                *(u32 *)(prim + 4) = ca;
                ca = *(u32 *)((k2 << 2) + (u32)s);
                cb = *(u32 *)((k1 << 2) + (u32)s);
                *(u32 *)(prim + 0x10) = cb;
                *(u32 *)(prim + 0x1C) = ca;
            }

            {
                u32 xy = *(u32 *)&s->sxy[0];
                gte_stsxy_mm(13, prim + 0x14);
                gte_stsxy_mm(14, prim + 0x20);
                *(u32 *)(prim + 8) = xy;
            }

            {
                u32 x1_, x2_, x3_;
                x1_ = *(u32 *)(p + 0xC);
                x2_ = *(u16 *)(p + 0x10) | (s->tpage << 16);
                x1_ += s->clutOffset << 16;
                x3_ = *(u16 *)(p + 0x14);
                prim[3] = 9;
                *(u32 *)(prim + 0xC) = x1_;
                *(u32 *)(prim + 0x18) = x2_;
                *(u16 *)(prim + 0x24) = x3_;
            }

            prim[7] = s->w0[3] ^ 8;
            o1 = (u32)ot;
            if (!(s->emitFlags & 1)) o1 = (u32)ot + (s->otz << 2);
            addp((u32 *)o1, prim);
            prim += 0x28;
            { p += 0x1C; continue; }
        }

        if (s->opz2 >= 0) { p += 0x1C; continue; }

        if (s->clip) {
            if (!(s->emitFlags & 4) && !(s->w0[3] & 2)) {
                s->w0[3] |= 2;
                if (s->w0[2]) {
                    s->tpage = (s->tpage & 0xFF9F) | 0x20;
                } else {
                    s->tpage &= 0xFF9F;
                }
            }

            {
                s32 zz; u32 ta, tb, tc, c;
                c = s->ci[1];
                gte_stszn_r(17, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                gte_lddp_n(zz);
                ta = *(u32 *)&s->sxy[1];
                tb = *(u32 *)&s->sxy[2];
                gte_nop();
                gte_dpcs_b();
                c = s->ci[2];
                tc = *(u32 *)&s->sxy[3];
                *(u32 *)(prim + 8) = ta;
                *(u32 *)(prim + 0x14) = tb;
                *(u32 *)(prim + 0x20) = tc;
                gte_strgb_m(prim + 4);
                gte_stszn_r(18, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                gte_lddp_n(zz);
                {
                    u32 y1, y2, y3;
                    y1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
                    gte_dpcs_b();
                    y1 += s->clutOffset << 16;
                    y2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
                    y3 = *(u16 *)(p + 0x16);
                    *(u32 *)(prim + 0xC) = y1;
                    *(u32 *)(prim + 0x18) = y2;
                    *(u16 *)(prim + 0x24) = y3;
                }

                c = s->ci[3];
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_ldrgb((CVECTOR *)((c << 2) + (u32)s));
                prim[3] = 9;
                gte_lddp(zz);
                prim[7] = s->w0[3] ^ 8;
                gte_dpcs_b();
            }

            addp(ot + s->otz, prim);
            gte_strgb_m(prim + 0x1C);
            prim += 0x28;

            if (!(s->clip & 2)) { p += 0x1C; continue; }
            {
                s32 zz; u32 q1;
                gte_ldRGB(-1);
                gte_stszn_r(17, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[1];
                q1 = *(u32 *)&s->sxy[2];
                gte_nop();
                gte_dpcs_b();
                *(u32 *)(prim + 0xC) = zz;
                *(u32 *)(prim + 0x14) = q1;
                gte_strgb_m(prim + 8);
                gte_stszn_r(18, zz);
                gte_lddp_n(zz);
                zz = *(u32 *)&s->sxy[3];
                gte_dpcs();
prim[3] = 7;
*(u32 *)(prim + 4) = 0xE1000240;
prim[0xB] = 0x32;
*(u32 *)(prim + 0x1C) = zz;
                gte_strgb_m(prim + 0x10);
                gte_stszn_r(19, zz);
                gte_lddp_n(zz);
                gte_dpcs();
            }

            addp(ot + s->otz, prim);
            gte_strgb_m(prim + 0x18);
            prim += 0x20;
            { p += 0x1C; continue; }
        }

        {
            u32 k0, k1, k2; u32 ca, cb;
            k0 = s->ci[1];
            k1 = s->ci[2];
            ca = *(u32 *)((k0 << 2) + (u32)s);
            k2 = s->ci[3];
            *(u32 *)(prim + 4) = ca;
            ca = *(u32 *)((k2 << 2) + (u32)s);
            cb = *(u32 *)((k1 << 2) + (u32)s);
            *(u32 *)(prim + 0x10) = cb;
            *(u32 *)(prim + 0x1C) = ca;
        }

        gte_stsxy_mm(13, prim + 8);
        gte_stsxy_mm(14, prim + 0x14);
        gte_stsxy_mm(12, prim + 0x20);
        { u32 x1, x2, x3;
        x1 = *(u16 *)(p + 0x10) | (*(u16 *)(p + 0xE) << 16);
        x2 = *(u16 *)(p + 0x14) | (s->tpage << 16);
        x1 += s->clutOffset << 16;
        x3 = *(u16 *)(p + 0x16);
        prim[3] = 9;
        *(u32 *)(prim + 0xC) = x1;
        *(u32 *)(prim + 0x18) = x2;
        *(u16 *)(prim + 0x24) = x3;
        }

        prim[7] = s->w0[3] ^ 8;
        o2 = (u32)ot;
        if (!(s->emitFlags & 1)) o2 += s->otz << 2;
        addp((u32 *)o2, prim);
        prim += 0x28;
    skip:
        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x3C);

    D_800EC414_gamePrim = prim;
    return p;
}
