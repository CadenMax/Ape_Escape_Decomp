#include "ctx.h"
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

typedef struct {
    s16 x, y, z;
    u8 life;
    u8 delay;
    s16 vx, vy, vz;
    s16 pad;
} Spark;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern Spark D_80144FD8_chargeSparks[];
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void SpecterLand_Boss2_UpdateChargeSparks_8013E22C(void) {
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    Spark *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;
    s32 c;
    u32 tp;
    u32 t2;

    for (i = 31; i >= 0; i--) {
        p = &D_80144FD8_chargeSparks[i];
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
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    prim = (LineG2T *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    for (i = 31; i >= 0; i--) {
        p = &D_80144FD8_chargeSparks[i];
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);
            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }
            v.vx = p->x - p->vx * 2;
            v.vy = p->y - p->vy * 2;
            v.vz = p->z - p->vz * 2;
            gte_ldv0(&v);
            gte_rtps();
            gte_stsxy(sxy1);
            c = (-0x80 - p->life * 8) & 0xFF;
            prim->tag.len = 5;
            tp = 0xE100023C;
            prim->c0 = (c << 16) | (c << 7) | c | 0x52000000;
            prim->xy0 = sxy0[0];
            prim->c1 = 0;
            t2 = sxy1[0];
            prim->tpage = tp;
            prim->xy1 = t2;
            prim->tag.addr = ot[otz].addr;
            ot[otz].addr = (u32)prim;
            prim++;
        }
    }
    D_800EC414_gamePrim = (u8 *)prim;
}
