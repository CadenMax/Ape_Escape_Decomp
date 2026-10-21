#include "ctx.h"
#include "tag24.h"
#include "game.h"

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
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} PolyFT3;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} PolyFT4;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

// Emits each visible face (faces with every vertex past x 0x180 or y 0x100, back-facing ones and ones whose first vertex
// has sz < 0x1B are skipped) as FT3/FT4 textured from the framebuffer being drawn into (tpage 0x101/0x111 = VRAM y
// 0/0x100 for bufIdx 0/1, db[bufIdx]'s draw area per Gfx_InitBuffers; u = screen x / 2 + 0x20, v = screen y). Stops at
// the first prim code outside 0x20-0x3C. No callers.
void Model_DrawScreenTex_8001C308(u32 *ot, Vert *v, Model *m) {
    Scratch *s;
    u8 *p;
    u8 *prim;
    s32 z;
    s32 zq;
    s32 t;
    s32 tp;

    s = (Scratch *)0x1F800000;
    prim = D_800EC410_game.prim;
    tp = 0x101;
    p = m->prims;

    if (D_800EC410_game.bufIdx != 0) {
        tp = 0x111;
    }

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
            gte_stsxy3_ft3(prim);
            ((PolyFT3 *)prim)->len = 7;
            ((PolyFT3 *)prim)->code = 0x25;
            ((PolyFT3 *)prim)->tpage = tp;
            ((PolyFT3 *)prim)->u0 = ((PolyFT3 *)prim)->x0 / 2 + 0x20;
            ((PolyFT3 *)prim)->v0 = ((PolyFT3 *)prim)->y0;
            ((PolyFT3 *)prim)->u1 = ((PolyFT3 *)prim)->x1 / 2 + 0x20;
            ((PolyFT3 *)prim)->v1 = ((PolyFT3 *)prim)->y1;
            ((PolyFT3 *)prim)->u2 = ((PolyFT3 *)prim)->x2 / 2 + 0x20;
            ((PolyFT3 *)prim)->v2 = ((PolyFT3 *)prim)->y2;
            prim += sizeof(PolyFT3);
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
            gte_stsxy3_ft4(prim);
            *(u32 *)&((PolyFT4 *)prim)->x3 = s->sxy[3];
            ((PolyFT4 *)prim)->len = 9;
            ((PolyFT4 *)prim)->code = 0x2D;
            ((PolyFT4 *)prim)->tpage = tp;
            ((PolyFT4 *)prim)->u0 = ((PolyFT4 *)prim)->x0 / 2 + 0x20;
            ((PolyFT4 *)prim)->v0 = ((PolyFT4 *)prim)->y0;
            ((PolyFT4 *)prim)->u1 = ((PolyFT4 *)prim)->x1 / 2 + 0x20;
            ((PolyFT4 *)prim)->v1 = ((PolyFT4 *)prim)->y1;
            ((PolyFT4 *)prim)->u2 = ((PolyFT4 *)prim)->x2 / 2 + 0x20;
            ((PolyFT4 *)prim)->v2 = ((PolyFT4 *)prim)->y2;
            ((PolyFT4 *)prim)->u3 = ((PolyFT4 *)prim)->x3 / 2 + 0x20;
            ((PolyFT4 *)prim)->v3 = ((PolyFT4 *)prim)->y3;
            prim += sizeof(PolyFT4);
            p += p[1] * 4;
            continue;
        default:
            goto done;
        }
    }
done:
    D_800EC414_gamePrim = prim;
}
