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
    u8 flag;
    u8 delay;
    u8 pad9;
    s16 dy;
} Spark;

typedef struct {
    u8 pad[0x24];
    s32 x;
    s32 y;
    s32 z;
} Obj;

extern GfxCtx D_800EC410;
extern u8 *D_800EC414;
extern MATRIX D_800E7980_viewMatrix;
extern Spark D_801427C0[];
extern u8 D_80141F88[];
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void Effect_SpawnFrom_8006974C(s32, Spark *, void *, s32);

void func_8013F06C(Obj *o) {
    u32 t;
    u32 t2;
    u32 t3;
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    Spark *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;

    for (i = 31, p = D_801427C0; i >= 0; i--, p++) {
        if (p->life != 0) {
            if (p->delay != 0) {
                p->delay--;
            } else {
                p->life--;
                p->x = (o->x + p->x * 7) / 8;
                p->y = (o->y + p->dy + p->y * 7) / 8;
                p->z = (o->z + p->z * 7) / 8;
            }
        }
    }
    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    prim = (LineG2T *)D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    for (i = 31, p = D_801427C0; i >= 0; i--, p++) {
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);
            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }
            if (p->flag == 0) {
                v.vx = o->x;
                v.vy = o->y + p->dy;
                v.vz = o->z;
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
                t3 = 0xE1000220;
                Effect_SpawnFrom_8006974C(0xCF, p, D_80141F88, 0);
            }
        }
    }
    D_800EC414 = (u8 *)prim;
}
