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
    u32 mode;
    u32 color;
    s16 x, y;
    u16 uv;
    u16 clut;
    u32 wh;
} Packet;

extern Game D_800EC410_game;
extern Particle *D_8013FD24_enemyShots;
extern MATRIX D_800E7980_viewMatrix;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void GalaxyMonkey_UpdateEnemyShots_80139AB4(void) {
    Packet *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    u32 frame = D_800EC410_game.frame >> 2;
    Particle *q;
    SVECTOR v;
    VECTOR unused;
    s32 i;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    q = D_8013FD24_enemyShots;
    for (i = 0; i < 32; i++, q++) {
        if (q->active) {
            s32 x = q->x;
            s32 y = q->y;
            if (x < -0x600 || x > 0x600 || y > 0x500 || y < -0x500) {
                q->active = 0;
            }
            v.vx = x - 0x40;
            v.vy = y - 0x40;
            v.vz = 0xA40;
            x += q->vx >> 8;
            y += q->vy >> 8;
            q->x = x;
            q->y = y;
            gte_ldv0_m(&v);
            gte_rtps();
            p->len = 5;
            p->mode = 0xE1000227;
            ((u8 *)&p->color)[3] = 0x65;
            p->uv = (((frame + i) & 3) << 4) + 0xC0;
            p->wh = 0x100010;
            p->clut = 0x391F;
            gte_stsxy_m(&p->x);
            addPrim24(ot, p);
            p++;
        }
    }
    D_800EC410_game.prim = p;
}
