#include "ctx.h"
#include "game.h"
#include "inline_n.h"
#include "tag24.h"
#include "gte_extra.h"


typedef struct {
    s16 x;
    s16 y;
    s16 pad4;
    s16 active;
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
extern Particle D_8013FD30_powerUps[5];
extern MATRIX D_800E7980_viewMatrix;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void GalaxyMonkey_UpdatePowerUps_8013B96C(void) {
    SVECTOR *sp = (SVECTOR *)0x1F800000;
    Packet *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    s32 i;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    for (i = 0; i < 5; i++) {
        if (D_8013FD30_powerUps[i].active) {
            s32 x = D_8013FD30_powerUps[i].x + (D_8013FD30_powerUps[i].vx >> 9);
            s32 y = D_8013FD30_powerUps[i].y + (D_8013FD30_powerUps[i].vy >> 9);
            s32 f;
            if (x < -0x600 || x > 0x600 || y > 0x500 || y < -0x500) {
                D_8013FD30_powerUps[i].active = 0;
                continue;
            }
            sp[4].vx = x - 0x80;
            sp[4].vy = y - 0x80;
            sp[4].vz = 0xA40;
            gte_ldv0_m(&sp[4]);
            gte_rtps();
            D_8013FD30_powerUps[i].x = x;
            D_8013FD30_powerUps[i].y = y;
            p->len = 5;
            p->mode = 0xE1000238;
            ((u8 *)&p->color)[3] = 0x65;
            f = (D_800EC410_game.frame >> 2) & 0x1F;
            if (f >= 7) {
                f = 0;
            }
            p->uv = (f << 5) | 0x4000;
            p->wh = 0x200020;
            p->clut = 0x3A5F;
            gte_stsxy_m(&p->x);
            addPrim24m(ot, p);
            p++;
        }
    }
    D_800EC410_game.prim = p;
}
