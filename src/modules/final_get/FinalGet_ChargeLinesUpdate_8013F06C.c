#include "ctx.h"
#include "finalget.h"
#include "game.h"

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
extern FinalGetChargeLine D_801427C0_chargeLines[];
extern u8 D_80141F88_effectScripts[];
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_SpawnFrom_8006974C(s32, FinalGetChargeLine *, void *, s32);

void FinalGet_ChargeLinesUpdate_8013F06C(FinalGetBoss *o) {
    u32 t;
    u32 t2;
    u32 t3;
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    FinalGetChargeLine *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;

    for (i = 31, p = D_801427C0_chargeLines; i >= 0; i--, p++) {
        if (p->life != 0) {
            if (p->delay != 0) {
                p->delay--;
            } else {
                p->life--;
                p->x = (o->posX + p->x * 7) / 8;
                p->y = (o->posY + p->dy + p->y * 7) / 8;
                p->z = (o->posZ + p->z * 7) / 8;
            }
        }
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    prim = (LineG2T *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 31, p = D_801427C0_chargeLines; i >= 0; i--, p++) {
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);

            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }

            if (p->effect == 0) {
                v.vx = o->posX;
                v.vy = o->posY + p->dy;
                v.vz = o->posZ;
                gte_ldv0(&v);
                gte_rtps();
                gte_stsxy(sxy1);
                t3 = 0xE1000220;
                prim->tag.len = 5;
                prim->c0 = 0x52A05A28;
                t = sxy0[0];
                prim->c1 = 0x1E140A;
                prim->xy0 = t;
                t2 = sxy1[0];
                prim->tpage = t3;
                prim->xy1 = t2;
                prim->tag.addr = ot[otz].addr;
                ot[otz].addr = (u32)prim;
                prim++;
            } else {
                // t3 is never read here; setting it on both paths keeps 0xE1000220 from being hoisted out of the loop, needed for the byte match
                t3 = 0xE1000220;
                Effect_SpawnFrom_8006974C(0xCF, p, D_80141F88_effectScripts, 0);
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)prim;
}
