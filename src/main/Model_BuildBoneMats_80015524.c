#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 unk4;
} ModelHdr;

typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    s16 z;
    u16 parent;
} Bone;

typedef struct {
    ModelHdr *unk0;
    u8 pad4[8];
    Bone *unkC;
    u8 pad10[4];
    MATRIX *unk14;
    u8 pad18[4];
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 pad22[2];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Model;

extern MATRIX D_800F47F0_poseMats[];
extern SVECTOR D_800F4BF0_boneAngles[];
extern MATRIX D_800E7980_viewMatrix;

extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

void Model_BuildBoneMats_80015524(Model *arg0, s32 flags) {
    MATRIX *m;
    s32 n;
    Bone *b;
    Bone *c;
    s32 i;

    m = arg0->unk14;
    n = arg0->unk0->unk4;
    if (flags & 4) {
        m->t[0] += arg0->unk24;
        m->t[1] += arg0->unk28;
        m->t[2] += arg0->unk2C;
    } else {
        m->t[0] = arg0->unk24;
        m->t[1] = arg0->unk28;
        m->t[2] = arg0->unk2C;
    }
    if (flags & 2) {
        b = arg0->unkC;
        D_800F47F0_poseMats[0] = *m;
        for (i = 0; i < n; i++) {
            func_8002FCE0(&D_800F4BF0_boneAngles[i], &D_800F47F0_poseMats[i + 1]);
            D_800F47F0_poseMats[i + 1].t[0] = b->x;
            D_800F47F0_poseMats[i + 1].t[1] = b->y;
            D_800F47F0_poseMats[i + 1].t[2] = b->z;
            func_8002FF70(&D_800F47F0_poseMats[b->parent], &D_800F47F0_poseMats[i + 1], &D_800F47F0_poseMats[i + 1]);
            b++;
        }
        arg0->unk1C = D_800F47F0_poseMats[1].t[0];
        arg0->unk1E = D_800F47F0_poseMats[1].t[1];
        arg0->unk20 = D_800F47F0_poseMats[1].t[2];
    }
    if (flags & 1) {
        c = arg0->unkC;
        func_8002FF70(&D_800E7980_viewMatrix, m, m);
        for (i = 0; i < n; i++) {
            func_8002FCE0(&D_800F4BF0_boneAngles[i], &m[i + 1]);
            m[i + 1].t[0] = c->x;
            m[i + 1].t[1] = c->y;
            m[i + 1].t[2] = c->z;
            func_8002FF70(&m[c->parent], &m[i + 1], &m[i + 1]);
            c++;
        }
    }
}
