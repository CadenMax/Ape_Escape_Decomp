#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uvc;
    s16 w, h;
} Prim;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Prim *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;
extern Prim *D_800EC414;
static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

static inline u32 UVC(s32 d) { u32 uc, vv; vv = (d / 4 * 16 + 0xA0) << 8; uc = ((d % 4) * 8 + 0x50) | 0x7C770000; return vv | uc; }

/* Draws time `t` as MM'SS"CC. `t` counts PAL frames (1/50 s): minutes t/3000,
 * seconds t/50 % 60, hundredths t % 50 * 2; -1 draws --'--"-- (the pause STATUS
 * page shows that for a level with no best time). */
void Hud_DrawTime_8005F9A8(s32 x, s32 y, u32 t) {
    Prim *p = D_800EC410.prim;
    u32 *ot = &D_800EC410.buf[D_800EC410.index].ot[0x1000];
    s32 i;
    s32 a, d0, d1, d2;

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            a = t / 3000;
            d2 = 10;
            d0 = a / 10;
            d1 = a % 10;
            break;
        case 1:
            a = t / 50 % 60;
            d2 = 11;
            d0 = a / 10;
            d1 = a % 10;
            break;
        case 2:
            a = t % 50 * 2;
            d2 = 0;
            d0 = a / 10;
            d1 = a % 10;
            break;
        }
        if (t == -1) {
            d1 = d0 = 12;
        }
        p->len = 5;
        p->mode = 0xE100025D;
        p->code = 0x65;
        p->x0 = x;
        p->y0 = y;
        p->w = 8;
        p->h = 0x10;
        p->uvc = UVC(d0);
        addp(ot, p);
        p++;
        x += 8;
        p->len = 5;
        p->mode = 0xE100025D;
        p->code = 0x65;
        p->x0 = x;
        p->y0 = y;
        p->w = 8;
        p->h = 0x10;
        p->uvc = UVC(d1);
        addp(ot, p);
        p++;
        x += 8;
        if (d2 != 0) {
            p->len = 5;
            p->mode = 0xE100025D;
            p->code = 0x65;
            p->x0 = x;
            p->y0 = y;
            p->w = 8;
            p->h = 0x10;
            p->uvc = UVC(d2);
            addp(ot, p);
            p++;
            x += 8;
        }
    }
    D_800EC414 = p;
}
