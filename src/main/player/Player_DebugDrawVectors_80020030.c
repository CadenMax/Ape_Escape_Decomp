#include "ctx.h"
#include "player.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
} Line;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

static inline void addp(u32 *ot, Line *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

void Player_DebugDrawVectors_80020030(void) {
    SVECTOR v;
    Line *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);

    p->len = 3;
    p->code = 0x40;
    p->r = 0xFF;
    p->g = 0;
    p->b = 0;
    v.vx = D_800EC2A0_player.posX;
    v.vy = D_800EC2A0_player.posY;
    v.vz = D_800EC2A0_player.posZ;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x0);
    v.vx += D_800EC2A0_player.targetDir.vx >> 3;
    v.vz += D_800EC2A0_player.targetDir.vz >> 3;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x1);
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p++;

    p->len = 3;
    p->code = 0x40;
    p->r = 0xFF;
    p->g = 0xFF;
    p->b = 0;
    v.vx = D_800EC2A0_player.posX;
    v.vy = D_800EC2A0_player.posY;
    v.vz = D_800EC2A0_player.posZ;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x0);
    v.vx += D_800EC2A0_player.dir.vx >> 3;
    v.vz += D_800EC2A0_player.dir.vz >> 3;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x1);
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, p);
    p++;
    D_800EC410_game.prim = p;
}
