#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 xy1;
    u32 xy2;
    u32 xy3;
} PolyF4;

extern Game D_800EC410_game;
extern MATRIX D_800EC3F0_cameraRot;
extern MATRIX D_800E7980_viewMatrix;
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Debug draw (callers gate it on ZAKO debug 'AreaDisp' D_800E78A5_zakoAreaDisp >= 2): flat red POLY_F4 (code 0x29: the semi-transparency bit 0x02 is clear), 2*w wide and h tall standing on pos, oriented by D_800EC3F0_cameraRot and the view matrix
void Zako_DebugDrawBox_800590EC(VECTOR *pos, s32 w, s32 h) {
    SVECTOR v[4];
    u32 sxy[4];
    MATRIX m;
    s32 otz;
    PolyF4 *p;
    Tag *ot;
    s32 idx;

    m = D_800EC3F0_cameraRot;
    v[0].vx = -w;
    v[0].vy = -h;
    v[0].vz = 0;
    v[1].vx = w;
    v[1].vy = -h;
    v[1].vz = 0;
    v[2].vx = -w;
    v[2].vy = 0;
    v[2].vz = 0;
    v[3].vx = w;
    v[3].vy = 0;
    v[3].vz = 0;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    m.t[2] = pos->vz;
    CompMatrix(&D_800E7980_viewMatrix, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv3c(v);
    gte_rtpt();
    gte_stsxy3c(sxy);
    gte_stszotz(&otz);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&sxy[3]);

    if ((u32)(otz - 1) < 0xFFF) {
        p = (PolyF4 *)D_800EC410_game.prim;
        idx = D_800EC410_game.bufIdx;
        p->tag.len = 5;
        p->c0 = 0x290000FF;
        p->xy0 = sxy[0];
        p->xy1 = sxy[1];
        p->xy2 = sxy[2];
        p->xy3 = sxy[3];
        ot = (Tag *)D_800EC410_game.db[idx].ot;
        p->tag.addr = ot[otz].addr;
        ot[otz].addr = (u32)p;
        p++;
        D_800EC410_game.prim = (u8 *)p;
    }
}
