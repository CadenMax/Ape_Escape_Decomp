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
    u8 active;
    u8 tick;
    s16 limit;
    s16 x, y, z;
    s16 pad0A;
    s16 vx;
    u16 vy;
    s16 vz;
    s16 pad12;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad22;
} Leaf;

typedef struct {
    s32 unk0;
    s32 otz;
    u32 sxy[4];
    MATRIX base;
    MATRIX out;
} Scratch;

extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern Leaf D_80142860_type4ELeaves[];
extern SVECTOR D_801426D8_leafQuadVerts[];
extern SVECTOR D_801426F0_leafQuadVert3;
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Frame hook: steps all 64 entries of D_80142860_type4ELeaves (0x24 bytes each: velocity, gravity +1 per frame held at 0xC, spin) without
// reading active, clears active once an entry's y passes its limit, and draws each entry still above its limit that is on screen as a POLY_FT4.
void ZakoAI_Type4E_DrawLeaves_8013E1E0(void) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;
    Leaf *p;
    PolyFT4 *prim;
    Tag *ot;
    s32 i;
    s32 sy;
    s32 xy;

    prim = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    sp->base = D_800E7980_viewMatrix;

    for (i = 0, p = D_80142860_type4ELeaves; i < 64; i++, p++) {
        p->tick++;
        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        p->vy++;
        if (p->vy >= 0xC && p->vy < 0x10) {
            p->vy = 0xC;
        }

        if (p->y > p->limit) {
            p->active = 0;
            continue;
        }

        p->rot.vx = (p->rot.vx + p->drx) & 0xFFF;
        p->rot.vy = (p->rot.vy + p->dry) & 0xFFF;
        p->rot.vz = (p->rot.vz + p->drz) & 0xFFF;
        RotMatrixZYX(&p->rot, &m);
        m.t[0] = p->x;
        m.t[1] = p->y;
        m.t[2] = p->z;
        CompMatrix(&sp->base, &m, &sp->out);
        SetRotMatrix(&sp->out);
        SetTransMatrix(&sp->out);
        gte_ldv3c(D_801426D8_leafQuadVerts);
        gte_rtpt();
        gte_stsxy3c(&sp->sxy[0]);
        gte_stszotz(&sp->otz);

        if ((u32)(sp->otz - 1) >= 0xFFF) {
            continue;
        }

        xy = sp->sxy[0];
        if ((u32)((s16)xy + 0x20) >= 0x1C1) {
            continue;
        }

        sy = xy >> 16;
        if (sy < -0x20) {
            continue;
        }

        if (sy > 0x120) {
            continue;
        }

        gte_ldv0(&D_801426F0_leafQuadVert3);
        gte_rtps();
        gte_stsxy(&sp->sxy[3]);
        prim->tag.len = 9;
        prim->c0 = 0x2D000000;
        prim->xy0 = sp->sxy[0];
        prim->xy1 = sp->sxy[1];
        prim->xy2 = sp->sxy[2];
        prim->xy3 = sp->sxy[3];
        prim->uv0 = 0x7DEDC0E0;
        prim->uv1 = 0x1BC0F7;
        prim->uv2 = 0xE7E0;
        prim->uv3 = 0xE7F7;
        prim->tag.addr = ot[sp->otz].addr;
        ot[sp->otz].addr = (u32)prim;
        prim++;
    }

    D_800EC410_game.prim = (u8 *)prim;
}
