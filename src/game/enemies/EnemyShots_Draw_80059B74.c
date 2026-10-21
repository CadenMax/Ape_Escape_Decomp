#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0xC];
    u8 type;
    u8 padD[3];
    u8 model;
    u8 pad11[2];
    u8 hide;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
    u16 clut;
    u16 tpage;
    s16 x;
    s16 y;
    s16 z;
    u8 pad22[2];
    s16 rot[3];
    s16 ground;                         // ground height, passed to Shadow_Draw_8001F624
    u8 pad2C[4];
} Elem;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;
typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 code;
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
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    union { struct { s16 x; s16 y; } s; u32 xy; } u;
    s32 z;
} Out;

typedef struct {
    s32 unk0[4];
} Model;

extern Elem D_800B8DF0_enemyShots[];
extern Model D_800F4CF0_itemModels[];
extern s32 D_800E7DC0_projVerts;
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;

extern void *memset(void *, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern void Matrix_FromDir_8001486C(s16 *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(Model *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(DrawBuf *, s32 *, Model *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 RotTransPers(SVECTOR *, Out *, s32 *, s32 *);
typedef union { VECTOR v; SVECTOR sv; } VU;

void EnemyShots_Draw_80059B74(void) {
    MATRIX m;
    VECTOR v2;
    VU u;
    Out o;
    Elem *e;
    s32 i;
    s32 d;
    s16 x;
    s32 y;
    s32 x1;
    u32 xl;
    s16 w;
    s16 h;
    s16 x0;
    s32 y0;
    PolyFT4 *p;
    Tag *ot;

    // dead store (y is set before every use); needed for the byte match
    y = 0;
    i = 15;
    e = D_800B8DF0_enemyShots;
    for (; i >= 0; i--, e++) {
        if (e->type == 0 || e->hide != 0 || e->type < 5) {
            continue;
        }

        if (e->type >= 6) {
            memset(&u, 0, 0x10);
            u.v.vx = e->x;
            u.v.vy = e->y;
            u.v.vz = e->z;
            v2 = u.v;
            Shadow_Draw_8001F624(&v2, e->ground, 0x20, 0);
            Matrix_FromDir_8001486C(e->rot, &m);
            m.t[0] = e->x;
            m.t[1] = e->y;
            m.t[2] = e->z;
            CompMatrix(&D_800E7980_viewMatrix, &m, &m);
            Model_ProjectRigid_800161E0(&D_800F4CF0_itemModels[e->model], &m, &D_800E7DC0_projVerts);
            Model_Draw_80017CF4((DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, &D_800F4CF0_itemModels[e->model]);
            continue;
        }

        SetRotMatrix(&D_800E7980_viewMatrix);
        SetTransMatrix(&D_800E7980_viewMatrix);
        u.sv.vx = e->x;
        u.sv.vy = e->y;
        u.sv.vz = e->z;
        d = RotTransPers(&u.sv, &o, &o.z, &o.z);
        if (d <= 0 || d >= 0x1000) {
            continue;
        }

        x = o.u.s.x; { s32 yy = o.u.s.y; if ((u16)(x + 0x20) > 0x1C0 || (y = yy) < -0x20 || y > 0x120) continue; } if (0) {
            continue;
        }

        w = e->w * 0x148 / d;
        h = e->h * 0x148 * 0x11D00 / 0x16800 / d;
        p = D_800EC410_game.prim;
        x0 = x - w / 2;
        xl = x0 & 0xFFFF; x1 = x0 + w;
        y0 = y - h;
        o.u.xy = (y0 << 16) | xl;
        ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p->len = 9;
        p->code = 0x2D000000;
        p->xy0 = o.u.xy;
        p->xy1 = (y0 << 16) | x1;
        p->xy2 = (y << 16) | xl;
        p->xy3 = (y << 16) | x1;
        p->uv0 = ((e->v << 8) | e->u) | (e->clut << 16);
        p->uv1 = ((e->v << 8) | (e->u + e->w)) | (e->tpage << 16);
        p->uv2 = e->u | ((e->v + e->h) << 8);
        p->uv3 = ((e->v + e->h) << 8) | (e->u + e->w);
        p->addr = ot[d].addr;
        ot[d].addr = (u32)p;
        p++; D_800EC410_game.prim = p;
    }
}
