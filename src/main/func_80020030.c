#include "ctx.h"
#include "player.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    s16 x1, y1;
} Line;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Line *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

static inline void addp(u32 *ot, Line *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

void func_80020030(void) {
    SVECTOR v;
    Line *p;
    u32 *ot;

    p = D_800EC410.prim;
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
    v.vx += D_800EC2A0_player.unk74.vx >> 3;
    v.vz += D_800EC2A0_player.unk74.vz >> 3;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x1);
    addp(D_800EC410.buf[D_800EC410.index].ot, p);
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
    addp(D_800EC410.buf[D_800EC410.index].ot, p);
    p++;
    D_800EC410.prim = p;
}
