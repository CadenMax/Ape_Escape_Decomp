#include "ctx.h"
#include "tag24.h"


typedef struct {
    u32 sxy;
    s32 sz;
} Vert;

typedef struct {
    u8 b0, b1, b2, code;
    u32 w1;
    u32 w2;
    u32 cols;
} Pkt;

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
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 clip;
} Scratch;

extern u8 *D_800EC414_gamePrim;

typedef union { Scratch *p; u32 i; } SP;

#define s (sp.p)
Pkt *Model_EmitG4_80018624(u32 *ot, Pkt *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    u8 *cp;
    u32 w0, w1;
    u32 a, b;
    u32 o0, o1, o2;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z0, z1, z2, z3, nr;
    s32 i0, i1;
    u32 t;
    u32 ec;
    u8 k7;

    prim = D_800EC414_gamePrim;
    ec = 0xE1000200;
    k7 = 7;
    cp = prim + 7;
loop:
    // do/while(0) around the loop body: its loop notes change register allocation; needed for the byte match
    do {
        w0 = p->w1;
        w1 = p->w2;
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
        // do/while(0) around the screen-bounds test: changes scheduling/allocation of the tests; needed for the byte match
        do {
        x0 = s->sxy[0].vx;
        //  high half of the (never stored) unaligned word at sxy[0].vy: lh with no HI temp,
        //            so the then-branch reload of sxy[1].vx survives cse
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

        if (s->otz < 0x1B) goto skip;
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
        } else {
            s->clip = 1;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && !s->clip) goto skip;

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        *(u32 *)s->w0 = *(u32 *)p;

        if (!(s->emitFlags & 4) && s->fogStart < s->otz) {
            s->w0[3] |= 2;
            s->w0[2] &= 0x60;
        }

        switch (((s->opz >> 31) & 2) | (s->opz2 > 0)) {
        case 0:
            o0 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o0 = (u32)ot + (s->otz << 2);
            }

            t = getaddr24(o0);
            setaddr24m(o0, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = 9;
                cp += 4;
            } else {
                cp[-4] = 8;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[0];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[1];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[3];
                gte_strgb_m(cp + 13);
                gte_stszn_r(19, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 21);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[0];
                c1 = s->ci[1];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                c0 = s->ci[2];
                c1 = s->ci[3];
                gte_strgbn_mm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_strgbn_nmm(20, cp + 13);
                gte_strgbn_mm(21, cp + 21);
            }

            *(u32 *)(cp + 1) = *(u32 *)&s->sxy[0];
            p++;
            *cp = s->w0[3];
            gte_stsxy_mm(12, prim + 0x20);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            cp += 0x24;
            prim += 0x24;
            break;
        case 1:
            o1 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o1 = (u32)ot + (s->otz << 2);
            }

            t = getaddr24(o1);
            setaddr24m(o1, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = k7;
                cp += 4;
            } else {
                cp[-4] = 6;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[0];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[1];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 13);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[0];
                c1 = s->ci[1];
                c2 = s->ci[2];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_ldrgb2_m(&s->cols[c2]);
                gte_strgbn_nmm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_strgbn_mm(22, cp + 13);
            }

            *(u32 *)(cp + 1) = *(u32 *)&s->sxy[0];
            p++;
            gte_stsxy_mm(13, cp + 9);
            gte_stsxy_mm(14, cp + 17);
            prim += 0x1C;
            *cp = s->w0[3] ^ 8;
            cp += 0x1C;
            break;
        case 2:
            o2 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o2 += s->otz << 2;
            }

            t = getaddr24(o2);
            setaddr24m(o2, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = k7;
                cp += 4;
            } else {
                cp[-4] = 6;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[1];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[3];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 13);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[1];
                c1 = s->ci[2];
                c2 = s->ci[3];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_ldrgb2_m(&s->cols[c2]);
                gte_strgbn_nmm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_strgbn_mm(22, cp + 13);
            }

            p++;
            gte_stsxy_mm(12, cp + 17);
            gte_stsxy_mm(13, cp + 1);
            gte_stsxy_mm(14, cp + 9);
            prim += 0x1C;
            *cp = s->w0[3] ^ 8;
            cp += 0x1C;
            break;
        case 3:
        // culled quads from the bounds/depth/fog tests above jump here; a break or continue there would need the
        // do/while(0) wrappers as targets, which is no plainer
        skip:
            p++;
            break;
        }
    } while (0);

    // goto rather than a do/while on this test: a real loop's notes change register allocation (byte match)
    if ((p->code & 0xFC) == 0x38) goto loop;
    D_800EC414_gamePrim = prim;
    return p;
}
