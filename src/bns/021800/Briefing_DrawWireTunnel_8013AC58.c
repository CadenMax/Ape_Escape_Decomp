#include "ctx.h"
#include "game.h"

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
    u8 r0, g0, b0, code;
    u32 xy0;
    u32 xy1;
} LINE_F2;

extern Game D_800EC410_game;
extern LINE_F2 *D_800EC414_gamePrim;
extern MATRIX D_800AF180_aspectMatrix;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

static inline void addp(u32 *ot, void *p) {
    u32 t = getaddr24(ot);
    setaddr24m(ot, (u32)p << 8);
    setaddr24m(p, t);
}

void Briefing_DrawWireTunnel_8013AC58(void) {
    LINE_F2 *p;
    u32 *ot;
    SVECTOR v;
    SVECTOR w;
    s32 z;
    s32 r;
    s32 k;
    s32 cx, cy;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.ot + 0xFFF;
    func_8002FB20(&D_800AF180_aspectMatrix);
    func_8002FB50(&D_800AF180_aspectMatrix);
    for (z = ~(D_800EC410_game.frame * 24) & 0xFF; z < 0x1FFF; z += 0x100) {
        r = func_8002FB70(z >> 2);
        cx = (func_8002FC40(z >> 1) * r) >> 17;
        cy = (func_8002FB70(z >> 1) * r) >> 17;
        v.vx = (func_8002FC40(0) >> 4) + cx;
        v.vy = (func_8002FB70(0) >> 4) + cy;
        v.vz = z;
        gte_ldv0(&v);
        gte_rtps();
        for (k = 0x20; k < 0x1001; k += 0x20) {
            w.vx = (func_8002FC40(k) >> 4) + cx;
            w.vy = (func_8002FB70(k) >> 4) + cy;
            w.vz = z;
            gte_ldv0(&w);
            gte_rtps();
            *(u32 *)&p->r0 = 0x8000;
            p->len = 3;
            p->code = 0x40;
            gte_stsxy2(&p->xy1);
            gte_stsxy1(&p->xy0);
            addp(ot, p);
            p++;
        }
    }
    D_800EC414_gamePrim = p;
}
