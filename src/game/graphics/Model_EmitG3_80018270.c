#include "ctx.h"
#include "tag24.h"

#define gte_ldsxy012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                             \
        "nop;"                                        \
        "mtc2   %1, $13;"                             \
        "nop;"                                        \
        "mtc2   %2, $14"                              \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_ldsz1_m( r0 ) __asm__ volatile ( "lwc2   $17, %0" : : "m"( *(r0) ) )
#define gte_ldsz2_m( r0 ) __asm__ volatile ( "lwc2   $18, %0" : : "m"( *(r0) ) )
#define gte_ldsz3_m( r0 ) __asm__ volatile ( "lwc2   $19, %0" : : "m"( *(r0) ) )
#define gte_ldrgb0_m( r0 ) __asm__ volatile ( "lwc2   $20, %0" : : "m"( *(r0) ) )
#define gte_ldrgb1_m( r0 ) __asm__ volatile ( "lwc2   $21, %0" : : "m"( *(r0) ) )
#define gte_ldrgb2_m( r0 ) __asm__ volatile ( "lwc2   $22, %0" : : "m"( *(r0) ) )
#define gte_stotz_m( r0 ) __asm__ volatile ( "swc2   $7, %0" : "=m"( *(r0) ) )

typedef struct {
    u32 sxy;
    s32 sz;
} Vert;

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[4];
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

typedef struct {
    u8 b0, b1, b2, code;
    u32 w1;
    u32 w2;
    u32 cols;
} Pkt;

extern u8 *D_800EC414_gamePrim;

typedef union { Scratch *p; u32 i; } SP;

#define s (sp.p)
Pkt *Model_EmitG3_80018270(u32 *ot0, Pkt *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    u8 *cp;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0; s16 x2;
    s16 y2; s32 y0;
    s32 mn, mx;
    s32 t;
    s32 i0, i1, i2;
    s32 c0, c1, c2;

    prim = D_800EC414_gamePrim;
    cp = prim + 7;
    // the primitive loop is built from goto loop / goto test rather than while/do-while,
    // so loop.c does not strength-reduce it; needed for the byte match
loop:
    do {
        w0 = p->w1;
        w1 = p->w2;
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
        i0 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (i0 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (i0 < mn) mn = i0;
        } else {
            mx = mn;
            if (mx < i0) mx = i0;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) goto skip;
        x0 = s->sxy[0].vy;
        i0 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (i0 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (i0 < mn) mn = i0;
        } else {
            mx = mn;
            if (mx < i0) mx = i0;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x100) goto skip;
        gte_stopz(&s->opz);
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->opz < 0) goto skip;

        if (s->otz < 0x1B) goto skip;

        if (!(s->emitFlags & 1) && s->otz - s->fogStart > 0x100) {
        skip:
            p++;
            goto test;
        }

        *(u32 *)s->w0 = *(u32 *)p;
        *(u32 *)s->ci = p->cols;
        y0 = s->ci[0];
        c1 = s->ci[1];
        c2 = s->ci[2];
        gte_ldrgb0_m(&s->cols[y0]);
        gte_ldrgb1_m(&s->cols[c1]);
        gte_ldrgb2_m(&s->cols[c2]);

        if (!(s->emitFlags & 4) && s->fogStart < s->otz) {
            s->w0[3] |= 2;
            s->w0[2] &= 0x60;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        b = (u32)ot0;

        if (!(s->emitFlags & 1)) {
            b += s->otz << 2;
        }

        t = getaddr24(b);
        setaddr24m(b, (u32)prim << 8);
        setaddr24m(cp - 7, t);
        mn = ((s->otz - s->fogStart) * s->fogScale) >> 12;
        s->otz = mn;

        if (mn >= 0) {
            if (mn < 0x1001) {
                x0 = mn;
            } else {
                x0 = 0x1000;
            }
        } else {
            x0 = 0;
        }

        s->otz = x0;

        if (s->fogScale != 0) {
            gte_lddp(x0);
            gte_dpct();
        }

        if (s->w0[3] & 2) {
            c0 = s->w0[2];
            cp[-4] = 7;
            *(u32 *)(cp - 3) = (c0 << 2) | 0xE1000200;
            cp += 4;
            prim += 4;
        } else {
            cp[-4] = 6;
        }

        p++;
        gte_strgb3_g3(prim);
        gte_stsxy3_g3(prim);
        prim += 0x1C;
        *cp = s->w0[3];
        cp += 0x1C;
        t = mx; // dead: keeps mx canonical over mn in cse; needed for the byte match
    } while (0); // loop notes: weights refs without loop.c strength reduction
test:
    if ((p->code & 0xFC) == 0x30) goto loop;
    D_800EC414_gamePrim = prim;
    return p;
}
