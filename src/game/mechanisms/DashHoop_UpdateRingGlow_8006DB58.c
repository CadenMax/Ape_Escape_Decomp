#include "ctx.h"
#include "player.h"
#include "game.h"
#include "gadget.h"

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
    union {
        u16 w;
        struct {
            u8 timer:5;
            u8 size:3;
            u8 rest;
        } b;
    } f;
} Part;

typedef struct {
    s32 seed;
    s32 otz;
    s32 sxy;
    s32 pad0C;
    s32 dx;
    s32 unk14;
    s32 dz;
    SVECTOR v;
    s32 flag;
    s32 rad;
} Scr;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;
extern Part D_800F4F90_hoopRingGlow[];
extern u16 D_800AE9D0_rand1;
extern MATRIX D_800E7980_viewMatrix;
extern s32 Game_PlayerInControl_8005DCA8(void);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

// Dash Hoop ring glow: with gadget 4 held and the player in control, counts down and draws the 40 D_800F4F90_hoopRingGlow particles; while u.dashHoop.dashing == 1 it respawns expired ones on a circle of radius u.dashHoop.charge/6 + 0x5A around Spike. Seen in the running game as a white-cyan glow band on the hoop's ring (ledger: 2026-10-09-ingame-tests-round3 R0, hoop vs hoop-stub). Called by Effects_UpdatePools_8006AA58.
void DashHoop_UpdateRingGlow_8006DB58(void) {
    Scr *scr = (Scr *)0x1F800000;
    Part *p;
    PolyFT4 *prim;
    Tag *ot;
    s32 i;
    s32 a;
    s32 xy;
    s32 sy;
    s32 k;
    s32 w, h;
    s32 x0, y0;

    if (D_800EC2A0_player.heldGadget != 4) {
        return;
    }

    if (Game_PlayerInControl_8005DCA8() == 0) {
        return;
    }

    scr->flag = 0;

    if (D_800F51E0_gadgets.u.dashHoop.dashing != 1) {
        scr->flag = 1;
    }

    scr->dx = D_800EC2A0_player.moveX * 2 / 3;
    scr->dz = D_800EC2A0_player.moveZ * 2 / 3;
    scr->seed = D_800AE9D0_rand1;
    scr->unk14 = D_800EC2A0_player.moveY;
    scr->v = *(SVECTOR *)D_800EC2A0_player.rootTrans;
    scr->rad = D_800F51E0_gadgets.u.dashHoop.charge / 6 + 0x5A;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    p = D_800F4F90_hoopRingGlow;
    prim = (PolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 39; i >= 0; i--, p++) {
        if ((p->f.w & 0x1F) == 0) {
            if (scr->flag != 0) {
                continue;
            }

            p->f.b.timer = ((scr->seed = scr->seed * 5 + 1) & 7) + 3;
            a = (scr->seed = scr->seed * 5 + 1) & 0xFFF;
            p->x = D_800EC2A0_player.posX + rcos(a) * scr->rad / 4096;
            p->y = scr->v.vy;
            p->z = D_800EC2A0_player.posZ + rsin(a) * scr->rad / 4096;
            p->f.b.size = ((scr->seed = scr->seed * 5 + 1) & 1) + 1;
        } else {
            p->f.b.timer--;
            if (p->f.b.timer < 3) {
                p->f.b.size = 3;
            }

            p->x += scr->dx;
            p->y = scr->v.vy;
            p->z += scr->dz;
        }

        gte_ldv0(p);
        gte_rtps();
        gte_stsxy(&scr->sxy);
        gte_stszotz(&scr->otz);
        xy = scr->sxy;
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

        if ((u32)(scr->otz - 1) >= 0xFFF) {
            continue;
        }

        k = p->f.b.size * scr->otz;
        if (k == 0) {
            continue;
        }

        w = 0x3D80 / k;
        h = 0x30B0 / k;
        x0 = xy & 0xFFFF;
        x0 -= w / 2;
        y0 = sy - h / 2;
        scr->sxy = (y0 << 16) | (x0 & 0xFFFF);
        prim->tag.len = 9;
        prim->c0 = 0x2F000000;
        prim->xy0 = scr->sxy;
        prim->xy1 = (y0 << 16) | (x0 + w);
        prim->xy2 = ((y0 + h) << 16) | (x0 & 0xFFFF);
        prim->xy3 = ((y0 + h) << 16) | (x0 + w);
        prim->uv0 = 0x7E2C4800;
        prim->uv1 = 0x7C4817;
        prim->uv2 = 0x5F00;
        prim->uv3 = 0x5F17;
        prim->tag.addr = ot[scr->otz].addr;
        ot[scr->otz].addr = (u32)prim;
        prim++;
    }

    D_800EC410_game.prim = (u8 *)prim;
}
