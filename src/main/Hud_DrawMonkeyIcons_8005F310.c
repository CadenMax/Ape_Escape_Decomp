#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Sprt *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxA;

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
    u8 pad812E[0x8136 - 0x812E];
    u16 unk8136;
    u8 pad8138[0x816E - 0x8138];
    s16 unk816E;
    u8 pad8170[0x8190 - 0x8170];
    s16 unk8190;
} GfxB;

typedef union {
    GfxA a;
    GfxB b;
} Gfx;

extern Gfx D_800EC410;
extern Sprt *D_800EC414;

static inline void addp0(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

/* Row of monkey heads at the bottom right: D_800EC410+0x8190 icons, the first
 * +0x816E drawn with a different sprite (probably caught vs. remaining). Some
 * rooms (0x11, 0x16..0x1E) draw a single blinking icon instead. */
void Hud_DrawMonkeyIcons_8005F310(s32 x, s32 y) {
    Sprt *p;
    u32 *ot;
    s32 step;
    u8 w;
    s32 i;
    u8 v;

    p = D_800EC410.a.prim;
    ot = &D_800EC410.a.buf[D_800EC410.a.index].ot[4096];
    if (D_800EC410.b.unk8136 == 1) {
        return;
    }
    if (D_800EC410.b.unk8190 == 0) {
        return;
    }
    if (D_800EC410.b.unk8136 == 2 && D_800EC410.b.unk812C == 0x1E) {
        return;
    }
    if ((D_800EC410.b.unk812C == 0x11 || (u16)(D_800EC410.b.unk812C - 0x16) < 9) && D_800EC410.b.unk8136 != 2) {
        p->len = 4;
        p->code = 0x65;
        p->x = x;
        p->y = y;
        v = 0xA0;
        if (D_800EC410.a.flags % 10 >= 6) {
            v = 0x80;
        }
        p->u = 0xE0;
        p->clut = 0x37FF;
        p->v = v;
        p->w = 0x20;
        p->h = 0x20;
        addp0(ot, p);
        p++;
    } else {
        step = 200 / D_800EC410.b.unk8190;
        if (step > 32) {
            step = 32;
        }
        for (i = 0; i < D_800EC410.b.unk8190; i++) {
            if (i < D_800EC410.b.unk816E) {
                p->len = 4;
                p->code = 0x67;
                p->x = x;
                p->y = y;
                w = 0x60;
                if (D_800EC410.a.flags % 10 >= 6) {
                    w = 0x40;
                }
                p->v = w;
                p->u = 0x80;
                p->clut = 0x3A3F;
                p->w = 0x20;
                p->h = 0x20;
                addp0(ot, p);
                p++;
            } else {
                p->len = 4;
                p->code = 0x67;
                p->x = x;
                p->y = y;
                w = 0x60;
                if (D_800EC410.a.flags % 10 >= 6) {
                    w = 0x40;
                }
                p->v = w;
                p->u = 0xA0;
                p->clut = 0x3A7F;
                p->w = 0x20;
                p->h = 0x20;
                addp1(ot, p);
                p++;
            }
            x -= step;
        }
    }
    ((Mode *)p)->len = 1;
    ((Mode *)p)->code = 0xE100020F;
    addp0(ot, p);
    p = (Sprt *)((Mode *)p + 1);
    D_800EC414 = p;
}
