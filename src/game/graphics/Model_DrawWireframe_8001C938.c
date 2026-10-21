#include "ctx.h"
#include "tag24.h"

//  LINE_F4 / LINE_F5 point stores at fixed offsets from the prim pointer --
// local, in the style of inline_n.h's gte_stsxy3_f3
#define gte_stsxy3_lf4( r0 ) __asm__ volatile (                 \
        "swc2   $12, 8( %0 );"                                  \
        "swc2   $13, 12( %0 );"                                 \
        "swc2   $14, 16( %0 );"                                 \
        "swc2   $12, 20( %0 )"                                  \
        :                                                       \
        : "r"( r0 )                                             \
        : "memory" )

#define gte_stsxy3_lf5( r0 ) __asm__ volatile (                 \
        "swc2   $12, 8( %0 );"                                  \
        "swc2   $13, 12( %0 );"                                 \
        "swc2   $14, 20( %0 );"                                 \
        "swc2   $12, 24( %0 )"                                  \
        :                                                       \
        : "r"( r0 )                                             \
        : "memory" )

typedef struct {
    u32 sxy;
    s16 sz;
    s16 pad;
} Vert;

typedef struct {
    u8 pad0[8];
    u8 *prims;
} Model;

typedef struct {
    u8 pad0[0x3C4];
    u32 sxy[4];
    s32 otz;
    s32 opz;
    s16 idx[4];
} Scratch;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
    u32 term;
} LineF4;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
    u32 xy4;
    u32 term;
} LineF5;

extern u8 *D_800EC414_gamePrim;

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

void Model_DrawWireframe_8001C938(u32 *ot, Vert *v, Model *m) {
    Scratch *s;
    u8 *p;
    u8 *prim;
    s32 z;
    s32 zq;
    s32 t;

    s = (Scratch *)0x1F800000;
    prim = D_800EC414_gamePrim;
    p = m->prims;

    for (;;) {
        switch (p[3] & 0xFC) {
        case 0x20:
        case 0x24:
        case 0x30:
        case 0x34:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            z = ((v[s->idx[0]].sz >> 2) + (v[s->idx[1]].sz >> 2) + (v[s->idx[2]].sz >> 2)) / 3;
            s->otz = z;

            if (z >= 0) {
                if (z < 0xFC0) {
                    t = z;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            gte_stsxy3_lf4(prim);
            ((LineF4 *)prim)->len = 6;
            ((LineF4 *)prim)->code = 0x4C;
            ((LineF4 *)prim)->term = 0x55555555;
            ((LineF4 *)prim)->r0 = 0;
            ((LineF4 *)prim)->g0 = 0xFF;
            ((LineF4 *)prim)->b0 = 0;
            prim += sizeof(LineF4);
            p += p[1] * 4;
            continue;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            s->idx[0] = ((u16 *)p)[2];
            s->sxy[0] = v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            s->sxy[1] = v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            s->sxy[2] = v[s->idx[2]].sxy;
            s->idx[3] = ((u16 *)p)[5];
            s->sxy[3] = v[s->idx[3]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if (((s->sxy[0] & 0xFFFF) > 0x180) & ((s->sxy[1] & 0xFFFF) > 0x180) & ((s->sxy[2] & 0xFFFF) > 0x180) & ((s->sxy[3] & 0xFFFF) > 0x180) ||
                ((s->sxy[0] >> 16) > 0x100) & ((s->sxy[1] >> 16) > 0x100) & ((s->sxy[2] >> 16) > 0x100) & ((s->sxy[3] >> 16) > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);

            if (s->opz < 0 || v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            zq = (v[s->idx[0]].sz >> 4) + (v[s->idx[1]].sz >> 4) + (v[s->idx[2]].sz >> 4) + (v[s->idx[3]].sz >> 4);
            s->otz = zq;

            if (zq >= 0) {
                if (zq < 0xFC0) {
                    t = zq;
                } else {
                    t = 0xFBF;
                }
            } else {
                t = 0;
            }

            s->otz = t;
            addp((u32 *)((u8 *)ot + (t << 2)), prim);
            ((LineF5 *)prim)->r0 = 0;
            ((LineF5 *)prim)->g0 = 0xFF;
            ((LineF5 *)prim)->b0 = 0;
            gte_stsxy3_lf5(prim);
            ((LineF5 *)prim)->xy2 = s->sxy[3];
            ((LineF5 *)prim)->len = 7;
            ((LineF5 *)prim)->code = 0x4C;
            ((LineF5 *)prim)->term = 0x55555555;
            prim += sizeof(LineF5);
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = prim;
}
