#include "ctx.h"
#include "game.h"
#include "inline_n.h"
#include "tag24.h"
#include "gte_extra.h"


typedef struct {
    s16 x;
    s16 y;
    s16 pad4;
    u8 pad6;
    u8 active;
    s16 vx;
    s16 vy;
} Particle;

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyG4;

extern Game D_800EC410_game;
extern Particle *D_8013FD20_playerShots;
extern MATRIX D_800E7980_viewMatrix;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void GalaxyMonkey_UpdatePlayerShots_801398C8(void) {
    PolyG4 *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    Particle *q;
    SVECTOR v;
    VECTOR unused;
    s32 i;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    q = D_8013FD20_playerShots;
    for (i = 0; i < 24; i++, q++) {
        if (q->active) {
            s32 x = q->x;
            s32 y = q->y;
            s32 sx, sy;
            if (x < -0x600 || x > 0x600 || y > 0x500 || y < -0x500) {
                q->active = 0;
            }
            v.vx = x;
            v.vy = y;
            v.vz = 0xA40;
            x += q->vx >> 5;
            y += q->vy >> 5;
            q->x = x;
            q->y = y;
            gte_ldv0_m(&v);
            gte_rtps();
            p->len = 9;
            p->code = 0x2F;
            p->uv0 = 0;
            p->uv1 = 0x1F;
            p->uv2 = 0x1F00;
            p->uv3 = 0x1F1F;
            p->clut = 0x3ADF;
            p->tpage = 0x38;
            gte_stsxy_m(&v);
            {
                s32 ax = q->vx >> 8;
                s32 ay = q->vy >> 8;
                sx = v.vx;
                sy = v.vy;
                p->x0 = sx + ax + (ay >> 1);
                p->y0 = sy + ay - (ax >> 1);
                p->x1 = sx + ax - (ay >> 1);
                p->y1 = sy + ay + (ax >> 1);
                p->x2 = sx + (ay >> 1);
                p->y2 = sy - (ax >> 1);
                p->x3 = sx - (ay >> 1);
                p->y3 = sy + (ax >> 1);
            }
            addPrim24(ot, p);
            p++;
        }
    }
    D_800EC410_game.prim = p;
}
