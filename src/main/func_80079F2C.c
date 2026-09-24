#include "ctx.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    PolyF4 *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[1];
    u8 pad2[0x813A - 0x40F8];
    s16 unk813A;
} Gfx;

extern Gfx D_800EC410;
extern PolyF4 *D_800EC414;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

s32 func_80079F2C(void) {
    PolyF4 *p;
    s32 a;
    s32 s;
    s32 c;
    s32 r;
    s32 j;
    s32 b;
    s32 ns;
    s32 nc;
    s32 nr;
    u32 *ot;

    p = D_800EC410.prim;
    if (D_800EC410.unk813A >= 25) {
        D_800EC410.unk813A = 24;
    }
    a = 0x2000 - (D_800EC410.unk813A << 13) / 24;
    s = func_8002FB70(a);
    c = func_8002FC40(a) * 320 / 384;
    r = a * 384 / 8192;
    for (j = 0x80; j <= 0x1000; j += 0x80) {
        b = a - j;
        ns = func_8002FB70(b);
        nc = func_8002FC40(b) * 320 / 384;
        if (b < 0) {
            nr = 0;
        } else {
            nr = b * 384 / 8192;
            if (nr > 256) {
                nr = 256;
            }
        }
        p->len = 5;
        p->color = 0;
        ((u8 *)&p->color)[3] = 0x28;
        p->x0 = (s >> 4) + 0xC0;
        p->y0 = (c >> 4) + 0x80;
        p->x1 = (ns >> 4) + 0xC0;
        p->y1 = (nc >> 4) + 0x80;
        p->x2 = ((s * r) >> 12) + 0xC0;
        p->y2 = ((c * r) >> 12) + 0x80;
        p->x3 = ((ns * nr) >> 12) + 0xC0;
        p->y3 = ((nc * nr) >> 12) + 0x80;
        ot = (u32 *)((u8 *)&D_800EC410.buf[D_800EC410.index] + 0x4000);
        addp1(ot, p);
        p++;
        s = ns;
        c = nc;
        r = nr;
    }
    D_800EC414 = p;
    return 0;
}
