#include "ctx.h"
#include "tag24.h"

// gte_nclip_bm (include/gte_extra.h): nclip + "memory" clobber, so cse does not forward the sxy word stores into the lw after it

typedef struct {
    u32 sxy;
    s32 sz;
} Vert;

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u8 pad3C6[2];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 mode;
    u16 tpage;
} Scratch;

extern u8 *D_800EC414_gamePrim;

typedef union { Scratch *p; u32 i; } SP;

#define s (sp.p)
u8 *Model_EmitF4_800191F8(u32 *ot, u8 *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b;
    u32 o0, o1, o2;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z, t;
    s32 i0, i1;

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
        gte_nclip_bm();
        // do/while(0): loop-depth weight steers the scratch base into t2; needed for the byte match.
        // The two goto skip jump out of it (a continue inside would only end the do/while(0))
        do {
        x0 = s->sxy[0].vx;
        // word load + shifts (combine -> lh): no HI temp, so the then-branch reload survives cse
        x1 = (s32)(*(u32 *)&s->sxy[1].vx << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vx;
        }

        x2 = s->sxy[2].vx;
        x3 = (s32)(*(u32 *)&s->sxy[3].vx << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vx;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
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

        gte_stopz_m(&s->opz);
        gte_ldsxy0_m(&s->sxy[3]);
        gte_nclip();
        gte_stopz(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].sz);
        gte_ldsz1_m(&v[i1].sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].sz);
        gte_ldsz3_m(&v[i1].sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);
        z = s->otz;
        if (z < 0x1B) { p += 0x10; continue; }
        if (!(s->emitFlags & 1) && z - s->fogStart > 0x100) { p += 0x10; continue; }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        switch (((s->opz >> 31) & 2) | (s->opz2 > 0)) {
        case 0:
            o0 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o0 = (u32)ot + (s->otz << 2);
            }

            {
                u32 t;
                t = getaddr24(o0);
                setaddr24m(o0, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (p[3] & 2) {
                *(u32 *)(prim + 4) = ((p[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 6;
                prim += 4;
            } else {
                prim[3] = 5;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            gte_strgb(prim + 4);
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            gte_stsxy3_f4x(prim);
            prim[7] = p[3];
            prim += 0x18;
            p += 0x10;
            break;
        case 1:
            o1 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o1 = (u32)ot + (s->otz << 2);
            }

            {
                u32 t;
                t = getaddr24(o1);
                setaddr24m(o1, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (s->w0[3] & 2) {
                *(u32 *)(prim + 4) = ((s->w0[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 5;
                prim += 4;
            } else {
                prim[3] = 4;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            {
            u32 q;
            q = *(u32 *)&s->sxy[0];
            gte_stsxy_mm(13, prim + 0xC);
            gte_stsxy_mm(14, prim + 0x10);
            *(u32 *)(prim + 8) = q;
            }

            gte_strgb(prim + 4);
            prim[7] = 0x20;
            prim += 0x14;
            { p += 0x10; continue; }
        case 2:
            o2 = (u32)ot;

            if (!(s->emitFlags & 1)) {
                o2 += s->otz << 2;
            }

            {
                u32 t;
                t = getaddr24(o2);
                setaddr24m(o2, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            if (s->w0[3] & 2) {
                *(u32 *)(prim + 4) = ((s->w0[2] << 2) & 0x9FF) | 0xE1000200;
                prim[3] = 5;
                prim += 4;
            } else {
                prim[3] = 4;
            }

            z = ((s->otz - s->fogStart) * s->fogScale) >> 12;
            *(u32 *)s->ci = *(u32 *)(p + 0xC);
            s->otz = z;

            if (z >= 0) {
                if (z < 0x1001) {
                    t = z;
                } else {
                    t = 0x1000;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            gte_ldrgb_m((CVECTOR *)((u8 *)s + (s->ci[0] << 2)));
            gte_lddp_n(t);
            gte_dpcs();
            gte_stsxy_mm(12, prim + 0x10);
            gte_stsxy_mm(13, prim + 8);
            gte_stsxy_mm(14, prim + 0xC);
            gte_strgb(prim + 4);
            prim[7] = 0x20;
            prim += 0x14;
            { p += 0x10; continue; }
        case 3:
        skip:
            p += 0x10;
            break;
        }
    } while ((p[3] & 0xFC) == 0x28);

    D_800EC414_gamePrim = prim;
    return p;
}
