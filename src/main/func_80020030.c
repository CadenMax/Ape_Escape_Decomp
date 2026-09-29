#include "ctx.h"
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

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    s32 unk60;
    s32 unk64;
    u8 pad68[0x74 - 0x68];
    s32 unk74;
    s32 unk78;
} StructEC2A0;

extern Gfx D_800EC410;
extern StructEC2A0 D_800EC2A0_player;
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
    v.vx = D_800EC2A0_player.unk24;
    v.vy = D_800EC2A0_player.unk28;
    v.vz = D_800EC2A0_player.unk2C;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x0);
    v.vx += (s16)D_800EC2A0_player.unk74 >> 3;
    v.vz += (s16)D_800EC2A0_player.unk78 >> 3;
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
    v.vx = D_800EC2A0_player.unk24;
    v.vy = D_800EC2A0_player.unk28;
    v.vz = D_800EC2A0_player.unk2C;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x0);
    v.vx += (s16)D_800EC2A0_player.unk60 >> 3;
    v.vz += (s16)D_800EC2A0_player.unk64 >> 3;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&p->x1);
    addp(D_800EC410.buf[D_800EC410.index].ot, p);
    p++;
    D_800EC410.prim = p;
}
