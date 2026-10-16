#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

extern u8 D_800AF210_zoomBlurTimer;
extern Game D_800EC410_game;

#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define getaddr(p) ((u32) ((P_TAG *) (p))->addr)
#define addPrim(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
#define setlen(p, _len) (((P_TAG *) (p))->len = (u8) (_len))
#define getTPage(tp, abr, x, y)                                                \
    ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) |           \
     (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))

// while D_800AF210_zoomBlurTimer counts down: redraws the other frame buffer (clip.y ^ 0x100) as two semi-transparent POLY_FT4 halves enlarged by 32 px on each side, between mask-bit DR_STP packets (0xE6): a zoom-blur afterimage
void Camera_DrawZoomBlur_8004CED4(void) {
    u32 *p;
    u32 *ot;
    u16 y;

    if (D_800AF210_zoomBlurTimer != 0) {
        D_800AF210_zoomBlurTimer--;
        p = D_800EC410_game.prim;
        ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        y = D_800EC410_game.db[D_800EC410_game.bufIdx].draw.clip.y ^ 0x100;

        setlen(p, 2);
        p[1] = 0xE6000000;
        p[2] = 0;
        addPrim(ot, p);
        p += 3;

        setlen(p, 9);
        p[1] = 0x2F000000;
        p[2] = 0xFFE0FFE0;
        p[4] = 0xFFE000C0;
        p[6] = 0x0120FFE0;
        p[8] = 0x012000C0;
        p[3] = 0;
        p[5] = 0xBF | (getTPage(2, 0, 0, y) << 16);
        ((u16 *) p)[14] = 0xFF00;
        ((u16 *) p)[18] = 0xFFBF;
        addPrim(ot, p);
        p += 10;

        setlen(p, 9);
        p[1] = 0x2F000000;
        p[2] = 0xFFE000C0;
        p[4] = 0xFFE001A0;
        p[6] = 0x012000C0;
        p[8] = 0x012001A0;
        p[3] = 0;
        p[5] = 0xBF | (getTPage(2, 0, 192, y) << 16);
        ((u16 *) p)[14] = 0xFF00;
        ((u16 *) p)[18] = 0xFFBF;
        addPrim(ot, p);
        p += 10;

        setlen(p, 2);
        p[1] = 0xE6000001;
        p[2] = 0;
        addPrim(ot, p);
        p += 3;

        D_800EC410_game.prim = p;
    }
}
