#include "ctx.h"
#include "game.h"
#include "tvtowerboss.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 tpage;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
} LineG2T;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern TVBossStreak D_80144370_chargeStreaks[];
extern u32 D_80143A9C_chargeStreakColors[];
extern u8 D_80143718_effectScripts[];
extern void Effect_SpawnFrom_8006974C(s32, TVBossStreak *, void *, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);

void TVTower_Boss_UpdateChargeEffect_8013E6E4(void) {
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    TVBossStreak *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;

    for (i = 31, p = D_80144370_chargeStreaks; i >= 0; i--, p++) {
        if (p->life != 0) {
            if (p->delay != 0) {
                p->delay--;
            } else {
                p->life--;
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
            }
        }
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    prim = (LineG2T *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 31, p = D_80144370_chargeStreaks; i >= 0; i--, p++) {
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);

            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }

            if (p->asEffect == 0) {
                v.vx = p->x - p->vx * 8;
                v.vy = p->y - p->vy * 8;
                v.vz = p->z - p->vz * 8;
                gte_ldv0(&v);
                gte_rtps();
                gte_stsxy(sxy1);
                prim->tag.len = 5;
                prim->tpage = 0xE100023C;
                prim->c0 = D_80143A9C_chargeStreakColors[p->color] | 0x52000000;
                prim->xy0 = sxy0[0];
                prim->c1 = 0;
                prim->xy1 = sxy1[0];
                prim->tag.addr = ot[otz].addr;
                ot[otz].addr = (u32)prim;
                prim++;
            } else {
                Effect_SpawnFrom_8006974C(p->color + 0xD1, p, D_80143718_effectScripts, 0);
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)prim;
}
