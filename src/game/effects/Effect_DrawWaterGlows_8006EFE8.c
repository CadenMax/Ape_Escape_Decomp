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
    u8 t;
    u8 pad;
} Ring;

typedef struct {
    s32 otz;
    s32 pad4;
    SVECTOR v[4];
    s32 sxy[4];
} Scr;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern Ring D_800F4F50_waterGlows[];
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Draws the D_800F4F50_waterGlows slots as flat textured quads: in game a soft pale patch of light on the water
// (under the boat; with this stubbed the patch goes and the ring effects stay; in-game check 2026-10-09). Was DrawRipples; the half-size (t*12 + 0x18) and the colour both shrink as the life t counts down. Called by Player_UpdateEffects_8006B860.
void Effect_DrawWaterGlows_8006EFE8(void) {
    Scr *scr;
    Ring *e;
    PolyFT4 *p;
    Tag *ot;
    s32 i;
    s32 t;
    s32 r;
    s32 xy;
    s16 y;

    scr = (Scr *)0x1F800000;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    i = 7;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = (PolyFT4 *)D_800EC410_game.prim;

    for (; i >= 0; i--) {
        if (D_800F4F50_waterGlows[i].t == 0) {
            continue;
        }

        t = D_800F4F50_waterGlows[i].t;
        D_800F4F50_waterGlows[i].t = t - 1;
        r = t * 12 + 0x18;
        scr->v[0].vx = D_800F4F50_waterGlows[i].x - r;
        scr->v[0].vy = D_800F4F50_waterGlows[i].y;
        scr->v[0].vz = D_800F4F50_waterGlows[i].z - r;
        scr->v[1].vx = D_800F4F50_waterGlows[i].x + r;
        scr->v[1].vy = D_800F4F50_waterGlows[i].y;
        scr->v[1].vz = D_800F4F50_waterGlows[i].z - r;
        scr->v[2].vx = D_800F4F50_waterGlows[i].x - r;
        scr->v[2].vy = D_800F4F50_waterGlows[i].y;
        scr->v[2].vz = D_800F4F50_waterGlows[i].z + r;
        scr->v[3].vx = D_800F4F50_waterGlows[i].x + r;
        scr->v[3].vy = D_800F4F50_waterGlows[i].y;
        scr->v[3].vz = D_800F4F50_waterGlows[i].z + r;
        gte_ldv3c(&scr->v[0]);
        gte_rtpt();
        gte_stsxy3c(&scr->sxy[0]);
        gte_ldv0(&scr->v[3]);
        gte_rtps();
        gte_stsxy(&scr->sxy[3]);
        gte_stszotz(&scr->otz);
        xy = scr->sxy[3];
        if ((u32)((s16)xy + 0x20) >= 0x1C1) {
            continue;
        }

        y = xy >> 16;
        if (y < -0x20) {
            continue;
        }

        if (y > 0x120) {
            continue;
        }

        if ((u32)(scr->otz - 1) >= 0xFFF) {
            continue;
        }

        {
        s32 c = D_800F4F50_waterGlows[i].t;
        p->tag.len = 9;
        p->c0 = (c << 20) | ((c * 3) << 10) | (c << 3) | 0x2E000000;
        }

        p->xy0 = scr->sxy[0];
        p->xy1 = scr->sxy[1];
        p->xy2 = scr->sxy[2];
        p->xy3 = scr->sxy[3];
        p->uv0 = 0x7CAC00C0;
        p->uv1 = 0x7C00EF;
        p->uv2 = 0x2FC0;
        p->uv3 = 0x2FEF;
        p->tag.addr = ot[scr->otz].addr;
        ot[scr->otz].addr = (u32)p;
        p++;
    }

    D_800EC414_gamePrim = (u8 *)p;
}
