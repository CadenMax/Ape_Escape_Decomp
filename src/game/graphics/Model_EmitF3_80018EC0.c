#include "ctx.h"
#include "tag24.h"

// local, gte_extra.h style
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
#define gte_ldrgb_m( r0 ) __asm__ volatile ( "lwc2   $6, %0" : : "m"( *(r0) ) )
#define gte_stotz_m( r0 ) __asm__ volatile ( "swc2   $7, %0" : "=m"( *(r0) ) )

#define gte_stsxy3_m( r0, r1, r2 ) __asm__ volatile (           \
        "swc2   $12, %0;"                                       \
        "swc2   $13, %1;"                                       \
        "swc2   $14, %2"                                        \
        : "=m"( *(long *)(r0) ), "=m"( *(long *)(r1) ),         \
          "=m"( *(long *)(r2) ) )

typedef struct {
    u32 sxy;
    s32 sz;
} Vert;

typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[0x3CC - 0x3C4];
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[8];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

extern u8 *D_800EC414_gamePrim;

typedef union { Scratch *p; u32 i; } SP;

#define s (sp.p)
u8 *Model_EmitF3_80018EC0(u32 *ot, u8 *p, Vert *v) {
    SP sp = { (Scratch *)0x1F800000 };
    u8 *prim;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0, x1; s16 x2;
    s32 mn, mx;
    s32 t, t2;
    s32 i0, i1, i2;
    s32 my; s16 y2;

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
            p += 0x10;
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
            p += 0x10;
            continue;
        }

        gte_stopz(&s->opz);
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

        if (s->opz < 0 || s->otz < 0x1B || (!(s->emitFlags & 1) && s->otz - s->fogStart > 0x100)) {
            p += 0x10;
            continue;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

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

        x0 = ((s->otz - s->fogStart) * s->fogScale) >> 12;
        s->otz = x0;
        gte_ldrgb_m(&s->cols[p[0xC]]);
        w1 = x0 >= 0;
        if (w1) {
            if (x0 < 0x1001) {
                t2 = x0;
            } else {
                t2 = 0x1000;
            }
        } else {
            t2 = 0;
        }

        s->otz = t2;
        gte_lddp(t2);
        gte_dpcs();

        if (p[3] & 2) {
            t = p[2];
            prim[3] = 5;
            *(u32 *)(prim + 4) = (t << 2) | 0xE1000200;
            prim += 4;
        } else {
            prim[3] = 4;
        }

        gte_strgb(prim + 4);
        gte_stsxy3_f3(prim);
        prim[7] = p[3];
        prim += 0x14;
        p += 0x10;
    } while ((p[3] & 0xFC) == 0x20);

    D_800EC414_gamePrim = prim;
    return p;
}
