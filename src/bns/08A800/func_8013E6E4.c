#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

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
    u8 flag;
    u8 col;
} Spark;

extern GfxCtx D_800EC410;
extern u8 *D_800EC414;
extern MATRIX D_800E7980_viewMatrix;
extern Spark D_80144370[];
extern u32 D_80143A9C[];
extern u8 D_80143718[];
extern void Effect_SpawnFrom_8006974C(s32, Spark *, void *, s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8013E6E4(void) {
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    Spark *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;

    for (i = 31, p = D_80144370; i >= 0; i--, p++) {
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
    prim = (LineG2T *)D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    for (i = 31, p = D_80144370; i >= 0; i--, p++) {
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);
            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }
            if (p->flag == 0) {
                v.vx = p->x - p->vx * 8;
                v.vy = p->y - p->vy * 8;
                v.vz = p->z - p->vz * 8;
                gte_ldv0(&v);
                gte_rtps();
                gte_stsxy(sxy1);
                prim->tag.len = 5;
                prim->tpage = 0xE100023C;
                prim->c0 = D_80143A9C[p->col] | 0x52000000;
                prim->xy0 = sxy0[0];
                prim->c1 = 0;
                prim->xy1 = sxy1[0];
                prim->tag.addr = ot[otz].addr;
                ot[otz].addr = (u32)prim;
                prim++;
            } else {
                Effect_SpawnFrom_8006974C(p->col + 0xD1, p, D_80143718, 0);
            }
        }
    }
    D_800EC414 = (u8 *)prim;
}
