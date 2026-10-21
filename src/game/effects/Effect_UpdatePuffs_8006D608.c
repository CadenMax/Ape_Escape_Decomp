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
    u8 life;
    u8 type;
} Puff;

typedef struct {
    s32 seed;
    union {
        s32 w;
        struct {
            u16 x;
            s16 y;
        } h;
    } sxy;

    s32 otz;
    SVECTOR v;
} Scr;

extern Game D_800EC410_game;
extern Puff D_800BAE60_puffs[32];
extern u16 D_800AE9D0_rand1;
extern MATRIX D_800E7980_viewMatrix;
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Ages and draws the D_800BAE60_puffs puffs as three screen-aligned textured FT4s each, modulated by a near-grey colour (red = c + 8, green = blue = c) and additively blended (5 texture frames: the texture sets the look; seen in the running game as soft pale yellow-white puffs, and in room 0x0C as an orange-white plume trailing a small creature (ledger: 2026-10-08-ingame-tests-round1 q0, puff-held / puff-room0C)); variants other than 1 jitter and rise, variant 2 is drawn smaller. Called by Effects_UpdatePools_8006AA58.
void Effect_UpdatePuffs_8006D608(void) {
    Scr *scr = (Scr *)0x1F800000;
    Puff *e;
    PolyFT4 *p;
    Tag *ot;
    s32 i, j;
    u32 c;
    s32 k;
    s32 tp;
    s32 xy;
    s32 sx;
    s16 sy;
    u8 w, h;
    s16 x0, y0;
    u32 col;
    u32 uvb;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    scr->seed = D_800AE9D0_rand1;

    for (i = 31, e = D_800BAE60_puffs; i >= 0; i--, e++) {
        if (e->life == 0) {
            continue;
        }

        c = (u8)(e->life * 2 + 0x10);
        col = (c << 16) | (c << 8) | (c + 8);
        tp = 0x3C;

        if (e->type != 1) {
            { s32 d = ((scr->seed = scr->seed * 5 + 1) & 0xF) + (u16)-7; e->x += d; }
            { s32 d = ((scr->seed = scr->seed * 5 + 1) & 0xF) + (u16)-0x1C; e->y += d; }
            { s32 d = ((scr->seed = scr->seed * 5 + 1) & 0xF) + (u16)-7; e->z += d; }
        }

        if (e->type == 2) {
            k = e->life * 2 + 4;
        } else {
            k = e->life * 3 + 0x10;
        }

        for (j = 2; j >= 0; j--) {
            scr->v.vx = e->x + ((scr->seed = scr->seed * 5 + 1) & 0xF) - 7;
            scr->v.vy = e->y + ((scr->seed = scr->seed * 5 + 1) & 0x1F) - 0x10;
            scr->v.vz = e->z + ((scr->seed = scr->seed * 5 + 1) & 0xF) - 7;
            gte_ldv0(&scr->v);
            gte_rtps();
            gte_stsxy(&scr->sxy.w);
            gte_stszotz(&scr->otz);
            xy = scr->sxy.w;
            sx = scr->sxy.h.x;
            sy = xy >> 16;

            if ((u16)(sx + 0x20) >= 0x1C1) {
                continue;
            }

            if (sy < -0x20) {
                continue;
            }

            if (sy > 0x120) {
                continue;
            }

            if ((u32)(scr->otz - 1) >= 0xFFF) {
                continue;
            }

            w = k * 0x3D80 / 48 / scr->otz;
            h = k * 0x16D2800 / 0x16800 / scr->otz;
            p->tag.len = 9;
            p->c0 = col | 0x2E000000;
            uvb = (tp << 16) | 0xC800;
            x0 = sx - (w >> 1);
            y0 = sy - (h >> 1);
            p->xy0 = (y0 << 16) | (x0 & 0xFFFF);
            p->xy1 = (y0 << 16) | (x0 + w);
            p->xy2 = ((y0 + h) << 16) | (x0 & 0xFFFF);
            p->xy3 = ((y0 + h) << 16) | (x0 + w);
            p->uv0 = ((4 - (e->life >> 1)) * 48) | 0x7C2CC800;
            p->uv1 = ((4 - (e->life >> 1)) * 48 + 0x2F) | uvb;
            p->uv2 = ((4 - (e->life >> 1)) * 48) | 0xFE00;
            p->uv3 = ((4 - (e->life >> 1)) * 48 + 0x2F) | 0xFE00;
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
        }

        e->life--;
    }

    D_800EC410_game.prim = (u8 *)p;
}
