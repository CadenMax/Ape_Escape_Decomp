#include "ctx.h"
#include "tag24.h"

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
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[4];
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 mode;
    u16 tpage;
} Scratch;

extern u8 *D_800EC414_gamePrim;

typedef union { Scratch *p; u32 i; } SP;

static inline void addp(u32 *o, void *q) { u32 t = getaddr24(o); setaddr24m(o, (u32)q << 8); setaddr24m(q, t); }
#define s (sp.p)
u8 *Model_EmitFT3_8001980C(u32 *ot, u8 *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1; s16 x2;
    s32 mn, mx;
    s32 t;
    s32 i0, i1, i2;
    s32 my; s16 y2;
    s32 zb, zc, nr;
    u8 fl;

    prim = D_800EC414_gamePrim;

    do {
        w0 = *(u32 *)(p + 4);
        w1 = *(u32 *)(p + 8);
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        a = v[a].sxy;
        b = v[b].sxy;
        c = w1 & 0xFFFF;
        *(u32 *)&s->idx[2] = w1;
        c = v[c].sxy;
        gte_ldsxy012(a, b, c);
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        *(u32 *)&s->sxy[2] = c;
        gte_nclip_b();
        x0 = s->sxy[0].vx;
        x1 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (x1 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (x1 < mn) mn = x1;
        } else {
            mx = mn;
            if (mx < x1) mx = x1;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) {
            p += 0x1C;
            continue;
        }

        gte_stopz(&s->opz);

        if (s->opz < 0) {
            p += 0x1C;
            continue;
        }

        x0 = s->sxy[0].vy;
        x1 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (x1 < x0) {
            my = mn;
            if (my < x0) my = x0;

            if (x1 < mn) mn = x1;
        } else {
            my = mn;
            if (my < x1) my = x1;

            if (x0 < mn) mn = x0;
        }

        if (my < 0 || mn > 0x100) {
            p += 0x1C;
            continue;
        }

        t = mx; // dead: keeps mx/my canonical over mn in cse; needed for the byte match
        t = my;
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) {
            p += 0x1C;
            continue;
        }

        nr = s->fogStart << 2;
        *(u32 *)s->w0 = *(u32 *)p;
        gte_ReadSZ123(x0, zb, zc);
        x0 = (x0 - nr) << 2;
        zb = (zb - nr) << 2;
        zc = (zc - nr) << 2;

        if (x0 < 0) x0 = 0;
        gte_ldsz1r(x0);

        if (zb < 0) zb = 0;
        gte_ldsz2r(zb);

        if (zc < 0) zc = 0;
        gte_ldsz3r(zc);

        if ((x0 == 0 && zb == 0 && zc == 0) || (x0 > 0x1000 && zb > 0x1000 && zc > 0x1000) || ((fl = s->emitFlags) & 1)) {
            s->mode = 0;
        } else if ((fl & 4) || (s->w0[3] & 2) || !s->w0[2]) {
            s->mode = 1;
        } else {
            s->mode = 3;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && s->mode == 0) {
            p += 0x1C;
            continue;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        s->tpage = *(u16 *)(p + 0x12);
        *(u32 *)s->ci = *(u32 *)(p + 0x18);

        if (s->mode != 0) {
            if (!(s->emitFlags & 4)) {
                x0 = s->w0[3];
                if (!(x0 & 2)) {
                    s->w0[3] = x0 | 2;

                    if (s->emitFlags & 8) {
                        s->tpage = s->tpage & 0xFF9F;
                    } else {
                        s->tpage = (s->tpage & 0xFF9F) | 0x20;
                    }
                }
            }

            gte_ReadSZ1(t);
            gte_ldrgb_m(&s->cols[s->ci[0]]);
            gte_lddp_n(t);
            gte_dpcs();
            gte_strgb_m(prim + 4);
            gte_ReadSZ2(t);
            gte_lddp(t);
            gte_dpcs();
            gte_strgb_m(prim + 0x10);
            gte_ReadSZ3r(t);
            gte_stsxy1_mm(prim + 0x14);
            gte_lddp(t);
            gte_dpcs();
            gte_strgb_m(prim + 0x1C);
            gte_stsxy2_mm(prim + 0x20);
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
            *(u32 *)(prim + 0x18) = *(u16 *)(p + 0x10) | (s->tpage << 16);
            *(u16 *)(prim + 0x24) = *(u16 *)(p + 0x14);
            prim[3] = 9;
            prim[7] = (s->w0[3] & 3) | 0x34;
            addp((u32 *)((u32)ot + (s->otz << 2)), prim);
            prim += 0x28;

            if (s->mode & 2) {
                gte_ldRGB(-1);
                gte_ReadSZ1(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[0];
                gte_dpcs();
                *(u32 *)(prim + 0xC) = t;
                gte_strgb_m(prim + 8);
                gte_ReadSZ2(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[1];
                gte_dpcs();
                *(u32 *)(prim + 4) = 0xE1000240;
                prim[3] = 7;
                prim[0xB] = 0x32;
                *(u32 *)(prim + 0x14) = t;
                gte_strgb_m(prim + 0x10);
                gte_ReadSZ3r(t);
                gte_lddp(t);
                t = *(u32 *)&s->sxy[2];
                gte_dpcs();
                *(u32 *)(prim + 0x1C) = t;
                gte_strgb_m(prim + 0x18);
                addp((u32 *)((u32)ot + (s->otz << 2)), prim);
                prim += 0x20;
            }
        } else {
            *(u32 *)(prim + 4) = *(u32 *)&s->cols[p[0x18]];
            *(u32 *)(prim + 8) = *(u32 *)&s->sxy[0];
            gte_stsxy1_mm(prim + 0x10);
            gte_stsxy2_mm(prim + 0x18);
            *(u32 *)(prim + 0xC) = *(u32 *)(p + 0xC) + (s->clutOffset << 16);
            *(u32 *)(prim + 0x14) = *(u16 *)(p + 0x10) | (s->tpage << 16);
            *(u16 *)(prim + 0x1C) = *(u16 *)(p + 0x14);
            prim[3] = 7;
            prim[7] = s->w0[3];
            b = (u32)ot;

            if (!(s->emitFlags & 1)) {
                b += s->otz << 2;
            }

            {
                u32 t;
                t = getaddr24(b);
                setaddr24m(b, (u32)prim << 8);
                setaddr24m(prim, t);
            }

            prim += 0x20;
        }

        p += 0x1C;
    } while ((p[3] & 0xFC) == 0x24);

    D_800EC414_gamePrim = prim;
    return p;
}
