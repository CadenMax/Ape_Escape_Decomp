#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 c1;
    u32 xy1;
    u32 uv1;
    u32 c2;
    u32 xy2;
    u16 uv2;
    u16 pad;
} PolyGT3;

typedef struct {
    s16 x, y, z;
    u8 life;
    u8 scale;
    s8 dx;
    s8 dz;
    s16 vy;
    u16 clut;
    u16 tpage;
    u8 u;
    u8 v;
    u8 du;
    u8 dv;
    SVECTOR rot;
    s16 floorY;
    s8 drz;
    s8 drx;
} Chunk;

typedef struct {
    u8 i0, i1, i2, pad;
} Face;

typedef struct {
    u8 pad[0x40];
    s32 sxy[8];
    s32 otz;
    s32 opz;
    MATRIX m;
    MATRIX cam;
} Scr;

extern Game D_800EC410_game;
extern Chunk D_800BB500_chunks[32];
extern MATRIX D_800E7980_viewMatrix;
extern SVECTOR D_800B20A4_chunkVerts[];
extern SVECTOR D_800B20BC_chunkVerts3[]; // = &D_800B20A4_chunkVerts[3]
extern SVECTOR D_800B20D4_chunkVerts6[]; // = &D_800B20A4_chunkVerts[6]
extern u32 D_800B20E4_chunkVertColors[];
extern Face D_800B2104_chunkFaces[];
extern void RotMatrix(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_Spawn_80069918(s32, void *);

static inline u32 mk(u32 a, u32 b) { return a | b; }

void Effect_UpdateChunks_800705C0(void) {
    Scr *scr = (Scr *)0x1F800000;
    VECTOR sc;
    Chunk *e;
    PolyGT3 *p;
    Tag *ot;
    Face *f;
    s32 i, j;
    u32 flag;
    u32 tp;
    u32 tpg;
    u32 uu, vv, cl, du, dv;
    u32 uv0, uv1, uv2;

    flag = (D_800EC410_game.room == 0x23) << 25;
    scr->cam = D_800E7980_viewMatrix;

    for (i = 31, e = D_800BB500_chunks; i >= 0; i--, e++) {
        if (e->life == 0) {
            continue;
        }

        e->rot.vx += e->drx;
        e->rot.vy += e->drx;            // vy also steps by drx (the struct has no y rate)
        e->rot.vz += e->drz;
        RotMatrix(&e->rot, &scr->m);
        sc.vx = e->scale << 6;
        sc.vy = e->scale << 6;
        sc.vz = e->scale << 6;
        ScaleMatrix(&scr->m, &sc);
        scr->m.t[0] = e->x;
        scr->m.t[1] = e->y;
        scr->m.t[2] = e->z;
        CompMatrix(&scr->cam, &scr->m, &scr->m);
        SetRotMatrix(&scr->m);
        SetTransMatrix(&scr->m);
        gte_ldv3c(D_800B20A4_chunkVerts);
        gte_rtpt();
        gte_stsxy3c(&scr->sxy[0]);
        gte_stszotz(&scr->otz);

        if ((u32)(scr->otz - 1) >= 0xFFF) {
            continue;
        }

        gte_ldv3c(D_800B20BC_chunkVerts3);
        gte_rtpt();
        gte_stsxy3c(&scr->sxy[3]);
        gte_ldv01c(D_800B20D4_chunkVerts6);
        gte_rtpt();
        gte_stsxy01c(&scr->sxy[6]);
        p = (PolyGT3 *)D_800EC410_game.prim;
        ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        tpg = e->tpage;
        uu = e->u;
        vv = e->v;
        cl = e->clut;
        du = e->du;
        dv = e->dv;

        for (j = 12, f = D_800B2104_chunkFaces; j > 0; j--, f++) {
            uv1 = (vv << 8) | ((u16)uu + du);
            gte_ldsxy3(scr->sxy[f->i0], scr->sxy[f->i1], scr->sxy[f->i2]);
            gte_nclip();
            gte_stopz(&scr->opz);

            if (scr->opz < 0) {
                continue;
            }

            p->tag.len = 9;
            p->c0 = (tpg & 0x9FF) | 0xE1000200;
            p->c0 = mk(flag, D_800B20E4_chunkVertColors[f->i0] | 0x34000000);
            p->xy0 = scr->sxy[f->i0];
            p->uv0 = (vv << 8) | (u16)uu | (cl << 16);
            p->c1 = D_800B20E4_chunkVertColors[f->i1];
            p->xy1 = scr->sxy[f->i1];
            p->uv1 = uv1 | (tpg << 16);
            p->c2 = D_800B20E4_chunkVertColors[f->i2];
            p->xy2 = scr->sxy[f->i2];
            p->uv2 = uu | ((vv + dv) << 8);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
        }

        D_800EC410_game.prim = (u8 *)p;
        e->x += e->dx;
        e->y += e->vy;
        e->z += e->dz;
        e->vy += 6;

        if (e->floorY < e->y) {
            e->y = e->floorY;
            e->dx /= 2;
            e->dz /= 2;
            e->vy = -e->vy / 2;
            if (e->vy < -0x30) {
                e->vy = -0x30;
            }

            if (--e->life != 0) {
                Effect_Spawn_80069918(4, e);
            }
        }
    }
}
