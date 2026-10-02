#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x60];
    u16 unk60;
    u8 pad62[0x16];
} DrawBuf;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 r1Z;                            // 0x08 local z of every r1-radius vertex (r2 vertices get z 0)
    s16 cx;
    s16 cy;
    u8 n;
    u8 padF;
    s16 r1;
    s16 r2;
    s16 angle;
    u16 clut;
    u8 u0;
    u8 v0;
    u8 du;
    u8 dv;
    u32 color;
    MATRIX m;
} Ring;

typedef struct {
    s32 otz[33];
    s32 sxy[33][2];
    MATRIX m;
    SVECTOR v[2];
} Scr;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030710(s32, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

// Draws a D_800BAFC0_rings ring: n textured quads of an annulus between radii r1 and r2 around (cx, cy), rotated by angle and its matrix. Called by Effect_UpdateRings_8006FF48 and bns SpecterLand_Boss1_UpdateShockwave.
void Effect_DrawRing_8006FA70(Ring *t) {
    Scr *scr = (Scr *)0x1F800000;
    s16 cx, cy;
    s32 *oz;
    s32 *sxy;
    s32 a;
    s32 r1, r2;
    PolyFT4 *p;
    Tag *ot;
    u32 u0, u, nu;
    u32 v;
    u16 du;
    u32 col;
    u32 clut;
    u32 v2;

    Matrix_Identity_8004639C(&scr->m);
    func_80030710(t->angle, &scr->m);
    func_8002FF70(&t->m, &scr->m, &scr->m);
    scr->m.t[0] = t->x;
    scr->m.t[1] = t->y;
    scr->m.t[2] = t->z;
    func_8002FF70(&D_800E7980_viewMatrix, &scr->m, &scr->m);
    func_8002FB20(&scr->m);
    func_8002FB50(&scr->m);
    cx = t->cx;
    cy = t->cy;
    r1 = t->r1;
    r2 = t->r2;
    sxy = scr->sxy[0];
    scr->v[1].vz = 0;
    scr->v[0].vz = t->r1Z;
    oz = scr->otz;
    for (a = 0x1000; a >= 0; a -= 0x1000 / t->n) {
        scr->v[1].vx = func_8002FC40(a) * r2 / 4096;
        scr->v[1].vy = func_8002FB70(a) * r2 / 4096;
        scr->v[0].vx = cx + func_8002FC40(a) * r1 / 4096;
        scr->v[0].vy = cy + func_8002FB70(a) * r1 / 4096;
        gte_ldv0(&scr->v[0]);
        gte_rtps();
        gte_stsxy(sxy);
        sxy++;
        gte_ldv0(&scr->v[1]);
        gte_rtps();
        gte_stsxy(sxy);
        sxy++;
        gte_stszotz(oz);
        oz++;
    }
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    u0 = t->u0;
    clut = t->clut;
    du = t->du;
    col = t->color;
    v2 = t->dv;
    v = t->v0;
    u = u0;
    {
    s32 (*q)[2] = scr->sxy;
    s32 *pz = scr->otz;
    for (a = 1; a <= t->n; pz++, q++, a++) {
        if ((u32)(*pz - 1) < 0xFFF) {
            nu = u0 + a * du / t->n;
            p->tag.len = 9;
            p->c0 = col | 0x2E000000;
            p->xy0 = q[0][0];
            p->xy1 = q[1][0];
            p->xy2 = q[0][1];
            p->xy3 = q[1][1];
            p->uv0 = (v << 8) | (u & 0xFF) | (clut << 16);
            p->uv1 = (v << 8) | (nu & 0xFF) | 0x3C0000;
            p->uv2 = (u8)u | ((v2 + v) << 8);
            p->uv3 = (u8)nu | ((v2 + v) << 8);
            p->tag.addr = ot[*pz].addr;
            ot[*pz].addr = (u32)p;
            p++;
        }
        u = nu;
    }
    }
    D_800EC410_game.prim = (u8 *)p;
}
