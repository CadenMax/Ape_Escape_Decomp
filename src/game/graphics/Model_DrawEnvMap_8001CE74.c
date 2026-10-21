#include "ctx.h"
#include "tag24.h"

typedef struct {
    s16 x, y;
} XY;

typedef struct {
    XY sxy;
    s16 sz;
    s16 pad;
} Vert;

typedef struct {
    u8 pad0[8];
    u8 *prims;
} Model;



typedef struct {
    u8 pad0[0x3CC];
    XY sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 pad3E8[4];
    s16 idx[4];
    u8 pad3F4[0];
    u8 flags;
} Scratch;

typedef struct {
    u16 uv;
    u16 pad[3];
} UvEnt;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u16 uv0;
    u16 clut;
    u32 xy1;
    u16 uv1;
    u16 tpage;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

extern u8 *D_800EC414_gamePrim;
extern UvEnt D_800EA126_vertWorkUV[];

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

void Model_DrawEnvMap_8001CE74(u32 *ot, Vert *v, Model *m) {
    u8 *p;
    Scratch *s;
    PolyFT4 *prim;
    u32 *o;
    s32 z;
    s32 zq;
    s32 t;
    s32 tq;
    s32 tp;
    s32 cl;

    p = m->prims;
    prim = (PolyFT4 *)D_800EC414_gamePrim;
    s = (Scratch *)0x1F800000;
    tp = 0x3D;
    cl = 0x7037;

    for (;;) {
        switch (p[3] & 0xFC) {
        case 0x20:
        case 0x24:
        case 0x30:
        case 0x34:
            s->idx[0] = ((u16 *)p)[2];
            *(u32 *)&s->sxy[0] = *(u32 *)&v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            *(u32 *)&s->sxy[1] = *(u32 *)&v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            *(u32 *)&s->sxy[2] = *(u32 *)&v[s->idx[2]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if ((s->sxy[0].x > 0x180) & (s->sxy[1].x > 0x180) & (s->sxy[2].x > 0x180) ||
                (s->sxy[0].y > 0x100) & (s->sxy[1].y > 0x100) & (s->sxy[2].y > 0x100)) {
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
            addp((s->flags & 1) ? ot : ot + t, prim);
            gte_stsxy3_ft3(prim);
            prim->len = 7;
            prim->code = 0x25;
            prim->tpage = tp;
            prim->clut = cl;
            prim->uv0 = D_800EA126_vertWorkUV[s->idx[0]].uv;
            prim->uv1 = D_800EA126_vertWorkUV[s->idx[1]].uv;
            prim->uv2 = D_800EA126_vertWorkUV[s->idx[2]].uv;
            prim = (PolyFT4 *)((u8 *)prim + 0x20);
            p += p[1] * 4;
            continue;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            s->idx[0] = ((u16 *)p)[2];
            *(u32 *)&s->sxy[0] = *(u32 *)&v[s->idx[0]].sxy;
            s->idx[1] = ((u16 *)p)[3];
            *(u32 *)&s->sxy[1] = *(u32 *)&v[s->idx[1]].sxy;
            s->idx[2] = ((u16 *)p)[4];
            *(u32 *)&s->sxy[2] = *(u32 *)&v[s->idx[2]].sxy;
            s->idx[3] = ((u16 *)p)[5];
            *(u32 *)&s->sxy[3] = *(u32 *)&v[s->idx[3]].sxy;
            gte_ldsxy3c(s->sxy);
            gte_nclip();

            if ((s->sxy[0].x > 0x180) & (s->sxy[1].x > 0x180) & (s->sxy[2].x > 0x180) & (s->sxy[3].x > 0x180) ||
                (s->sxy[0].y > 0x100) & (s->sxy[1].y > 0x100) & (s->sxy[2].y > 0x100) & (s->sxy[3].y > 0x100)) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz);
            gte_ldsxy0(*(u32 *)&s->sxy[3]);
            gte_nclip();

            if (v[s->idx[0]].sz < 0x1B) {
                p += p[1] * 4;
                continue;
            }

            gte_stopz(&s->opz2);

            if (s->opz < 0 && s->opz2 > 0) {
                p += p[1] * 4;
                continue;
            }

            zq = (v[s->idx[0]].sz >> 4) + (v[s->idx[1]].sz >> 4) + (v[s->idx[2]].sz >> 4) + (v[s->idx[3]].sz >> 4);
            s->otz = zq;

            if (zq >= 0) {
                if (zq < 0xFC0) {
                    tq = zq;
                } else {
                    tq = 0xFBF;
                }
            } else {
                tq = 0;
            }

            s->otz = tq;
            o = ot;

            if (!(s->flags & 1)) {
                o += tq;
            }

            addp(o, prim);
            prim->xy0 = *(u32 *)&s->sxy[0];
            gte_stsxy3(&prim->xy3, &prim->xy1, &prim->xy2);
            prim->len = 9;
            prim->code = 0x2D;
            prim->tpage = tp;
            prim->clut = cl;
            prim->uv0 = D_800EA126_vertWorkUV[s->idx[0]].uv;
            prim->uv1 = D_800EA126_vertWorkUV[s->idx[1]].uv;
            prim->uv2 = D_800EA126_vertWorkUV[s->idx[2]].uv;
            prim->uv3 = D_800EA126_vertWorkUV[s->idx[3]].uv;
            prim++;
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = (u8 *)prim;
}
