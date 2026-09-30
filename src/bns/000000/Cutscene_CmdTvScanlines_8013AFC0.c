#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

extern Game D_800EC410_game;
extern s32 D_8013C7F0_jitterTimer;
extern u16 D_800AE9D0_rand1;
extern void func_8002B3A0(void *, Rect *, s32, s32);

static inline u16 rnd(void) {
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    return D_800AE9D0_rand1 >> 8;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

void Cutscene_CmdTvScanlines_8013AFC0(void) {
    Rect r;
    u8 *p;
    u32 *ot;
    s32 yoff, c, i, j, d, y;
    s32 t, lim, off;
    s32 amp;

    p = D_800EC410_game.prim;
    yoff = (D_800EC410_game.bufIdx != 0) << 8;
    r.x = 0;
    r.y = yoff + 0xFE;
    r.w = 0x180;
    r.h = 1;
    ot = D_800EC410_game.ot;
    func_8002B3A0(p, &r, 0, yoff + 0xFF);
    addp(ot, p);
    p += 0x18;
    c = 0x104 - D_800EC410_game.frame % 300;
    for (i = 1; i < 0x100; i += 2) {
        d = c - i;
        if (d < 0) {
            d = -d;
        }
        if (d < 26) {
            *(u32 *)(p + 4) = 0x202020;
            *(u32 *)(p + 0xC) = 0x101010;
        } else {
            *(u32 *)(p + 4) = 0x101010;
            *(u32 *)(p + 0xC) = 0x202020;
        }
        p[3] = 4;
        p[7] = 0x52;
        *(s16 *)(p + 8) = 0;
        *(s16 *)(p + 0xA) = i;
        *(s16 *)(p + 0x10) = 0x180;
        *(s16 *)(p + 0x12) = i;
        addp(ot, p);
        p += 0x78;
        p[3] = 1;
        *(u32 *)(p + 4) = 0xE1000240;
        addp(ot, p);
        p += 0x30;
    }
    D_800EC410_game.prim = p;
    t = D_8013C7F0_jitterTimer;
    D_8013C7F0_jitterTimer = t - 1;
    if (t >= 11) {
        lim = 0;
        amp = 4;
    } else {
        lim = 10;
        amp = 4;
        if (t <= 0) {
            D_8013C7F0_jitterTimer = (u16)(rnd() % 200) + 20;
        }
    }
    y = (D_800EC410_game.bufIdx != 0) << 8;
    for (j = 0; j < 0x100; j += 2, y += 2) {
        if ((u16)(rnd() % 100) <= lim) {
            off = rnd() % amp + amp / 2;
            if (off < 0) {
                r.x = -off;
                r.y = (yoff + 0xFF);
                r.w = off + 0x180;
                r.h = 1;
                func_8002B3A0(p, &r, 0, y);
                addp(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                func_8002B3A0(p, &r, 0, (yoff + 0xFF));
                addp(ot, p);
                p += 0x18;
            }
            if (off > 0) {
                r.x = 0;
                r.y = (yoff + 0xFF);
                r.w = 0x180 - off;
                r.h = 1;
                func_8002B3A0(p, &r, off, y);
                addp(ot, p);
                p += 0x18;
                r.x = 0;
                r.y = y;
                r.w = 0x180;
                r.h = 1;
                func_8002B3A0(p, &r, 0, (yoff + 0xFF));
                addp(ot, p);
                p += 0x18;
            }
        }
    }
    D_800EC410_game.prim = p;
}
