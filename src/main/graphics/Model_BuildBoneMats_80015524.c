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

void Model_BuildBoneMats_80015524(Model *mdl, s32 flags) {
    MATRIX *m;
    s32 n;
    Bone *b;
    Bone *c;
    s32 i;

    m = mdl->unk14;
    n = mdl->unk0->unk4;
    if (flags & 4) {
        m->t[0] += mdl->unk24;
        m->t[1] += mdl->unk28;
        m->t[2] += mdl->unk2C;
    } else {
        m->t[0] = mdl->unk24;
        m->t[1] = mdl->unk28;
        m->t[2] = mdl->unk2C;
    }
    if (flags & 2) {
        b = mdl->unkC;
        D_800F47F0_poseMats[0] = *m;
        for (i = 0; i < n; i++) {
            func_8002FCE0(&D_800F4BF0_boneAngles[i], &D_800F47F0_poseMats[i + 1]);
            D_800F47F0_poseMats[i + 1].t[0] = b->x;
            D_800F47F0_poseMats[i + 1].t[1] = b->y;
            D_800F47F0_poseMats[i + 1].t[2] = b->z;
            func_8002FF70(&D_800F47F0_poseMats[b->parent], &D_800F47F0_poseMats[i + 1], &D_800F47F0_poseMats[i + 1]);
            b++;
        }
        mdl->unk1C = D_800F47F0_poseMats[1].t[0];
        mdl->unk1E = D_800F47F0_poseMats[1].t[1];
        mdl->unk20 = D_800F47F0_poseMats[1].t[2];
    }
    if (flags & 1) {
        c = mdl->unkC;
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
