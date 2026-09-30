#include "ctx.h"
#include "inline_n.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
} PolyG3;

typedef struct {
    Tag tag;
    u32 code;
} Tpage;

typedef struct {
    s16 x, y, z;
    s16 floor;
    s8 vx;
    s8 vy;
    s8 vz;
    u8 life;
} Spark;

typedef struct {
    SVECTOR v[3];
    u8 pad[8];
} Tri;

typedef struct {
    MATRIX m;
    MATRIX base;
    SVECTOR rot;
    Tri tri[4];
    u32 sxy[3];
    s32 otz;
} Scratch;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern u16 D_800AE9D0_rand1;
extern Spark D_80141880_debris[];
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Sound_PlaySE_800878D0(s32);

// // The pool's init is 0x80140D60, a 10-instruction function that the segment dump keeps inside T_80140280 (no C file).
s32 Gimmick_DebrisUpdate_80140F78(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Spark *p;
    PolyG3 *prim;
    Tag *ot;
    s32 i;
    s32 v;

    sp->base = D_800E7980_viewMatrix;
    v = 0x1C;
    sp->tri[0].v[0].vx = -v;
    sp->tri[0].v[0].vy = -v;
    sp->tri[0].v[0].vz = 0;
    sp->tri[0].v[1].vx = v;
    sp->tri[0].v[1].vy = -v;
    sp->tri[0].v[1].vz = 0;
    sp->tri[0].v[2].vx = 0;
    sp->tri[0].v[2].vy = v;
    sp->tri[0].v[2].vz = 0;
    sp->tri[1].v[0].vx = -v * 2;
    sp->tri[1].v[0].vy = -v * 2;
    sp->tri[1].v[0].vz = 0;
    sp->tri[1].v[1].vx = v * 2;
    sp->tri[1].v[1].vy = -v * 2;
    sp->tri[1].v[1].vz = 0;
    sp->tri[1].v[2].vx = 0;
    sp->tri[1].v[2].vy = v * 2;
    sp->tri[1].v[2].vz = 0;
    sp->tri[2].v[0].vx = -v / 3;
    sp->tri[2].v[0].vy = -v * 2;
    sp->tri[2].v[0].vz = 0;
    sp->tri[2].v[1].vx = v / 3;
    sp->tri[2].v[1].vy = -v * 2;
    sp->tri[2].v[1].vz = 0;
    sp->tri[2].v[2].vx = 0;
    sp->tri[2].v[2].vy = v * 3;
    sp->tri[2].v[2].vz = 0;
    sp->tri[3].v[0].vx = -v / 2;
    sp->tri[3].v[0].vy = -v / 2;
    sp->tri[3].v[0].vz = 0;
    sp->tri[3].v[1].vx = v / 2;
    sp->tri[3].v[1].vy = -v / 2;
    sp->tri[3].v[1].vz = 0;
    sp->tri[3].v[2].vx = 0;
    sp->tri[3].v[2].vy = v / 2;
    sp->tri[3].v[2].vz = 0;
    prim = (PolyG3 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    for (i = 15; i >= 0; i--) {
        p = &D_80141880_debris[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 4;
            if (p->y > p->floor) {
                p->y = p->floor;
                p->vy = -p->vy / 3;
                Effect_Spawn_80069918(4, p);
                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) == 0) {
                    Sound_PlaySE_800878D0(0x67);
                }
                if (p->vy >= -0xB) {
                    p->life = 0;
                    continue;
                }
            }
            sp->rot.vx = (p->life << 7) & 0xFFF;
            sp->rot.vy = (p->life << 7) & 0xFFF;
            sp->rot.vz = (p->life << 7) & 0xFFF;
            func_8002FCE0(&sp->rot, &sp->m);
            sp->m.t[0] = p->x;
            sp->m.t[1] = p->y;
            sp->m.t[2] = p->z;
            func_8002FF70(&sp->base, &sp->m, &sp->m);
            func_8002FB20(&sp->m);
            func_8002FB50(&sp->m);
            gte_ldv3c(&sp->tri[i & 3]);
            gte_rtpt();
            gte_stsxy3c(sp->sxy);
            gte_stszotz(&sp->otz);
            if ((u32)(sp->otz - 1) < 0xFFF) {
                prim->tag.len = 6;
                prim->c0 = 0x323C8028;
                prim->c1 = 0x1E4014;
                prim->c2 = 0xA1C00;
                prim->xy0 = sp->sxy[0];
                prim->xy1 = sp->sxy[1];
                prim->xy2 = sp->sxy[2];
                prim->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim++;
                ((Tpage *)prim)->tag.len = 1;
                ((Tpage *)prim)->code = 0xE1000220;
                ((Tpage *)prim)->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim = (PolyG3 *)((Tpage *)prim + 1);
            }
        }
    }
    D_800EC414_gamePrim = (u8 *)prim;
    return 0;
}
