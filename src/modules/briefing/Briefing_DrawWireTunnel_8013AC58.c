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

extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 rsin(s32);
extern s32 rcos(s32);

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
    SetRotMatrix(&D_800AF180_aspectMatrix);
    SetTransMatrix(&D_800AF180_aspectMatrix);

    for (z = ~(D_800EC410_game.frame * 24) & 0xFF; z < 0x1FFF; z += 0x100) {
        r = rsin(z >> 2);
        cx = (rcos(z >> 1) * r) >> 17;
        cy = (rsin(z >> 1) * r) >> 17;
        v.vx = (rcos(0) >> 4) + cx;
        v.vy = (rsin(0) >> 4) + cy;
        v.vz = z;
        gte_ldv0(&v);
        gte_rtps();

        for (k = 0x20; k < 0x1001; k += 0x20) {
            w.vx = (rcos(k) >> 4) + cx;
            w.vy = (rsin(k) >> 4) + cy;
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
