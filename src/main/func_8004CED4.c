#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad[2];
} DISPENV;

typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    u32 unk0;
    u32 *ptr;
    u32 unk8;
    s32 curBuf;
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0xFFE];
} DB;

extern u8 D_800AF210;
extern DB D_800EC410[2];

#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define getaddr(p) ((u32) ((P_TAG *) (p))->addr)
#define addPrim(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
#define setlen(p, _len) (((P_TAG *) (p))->len = (u8) (_len))
#define getTPage(tp, abr, x, y)                                                \
    ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) |           \
     (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))

void func_8004CED4(void) {
    u32 *p;
    u32 *ot;
    u16 y;

    if (D_800AF210 != 0) {
        D_800AF210--;
        p = D_800EC410[0].ptr;
        ot = D_800EC410[D_800EC410[0].curBuf].ot;
        y = D_800EC410[D_800EC410[0].curBuf].disp.disp.y ^ 0x100;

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

        D_800EC410[0].ptr = p;
    }
}
