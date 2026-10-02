#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
} ModelHdr;

typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    s16 z;
    u16 parent;
} Bone;

typedef struct {
    ModelHdr *model;                    // model header (bone count at +4)
    u8 pad4[8];
    Bone *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    u8 pad10[4];
    MATRIX *boneMats;                   // MATRIX * per bone (D_800E9D20_boneMats)
    u8 pad18[4];
    u16 rootTransX;                     // root-bone translation (poseMats[1].t)
    u16 rootTransY;                     // root-bone translation (poseMats[1].t)
    u16 rootTransZ;                     // root-bone translation (poseMats[1].t)
    u8 pad22[2];
    s32 posX;                           // position (bone 0 matrix translation)
    s32 posY;                           // position (bone 0 matrix translation)
    s32 posZ;                           // position (bone 0 matrix translation)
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

    m = mdl->boneMats;
    n = mdl->model->boneCount;
    if (flags & 4) {
        m->t[0] += mdl->posX;
        m->t[1] += mdl->posY;
        m->t[2] += mdl->posZ;
    } else {
        m->t[0] = mdl->posX;
        m->t[1] = mdl->posY;
        m->t[2] = mdl->posZ;
    }
    if (flags & 2) {
        b = mdl->bones;
        D_800F47F0_poseMats[0] = *m;
        for (i = 0; i < n; i++) {
            func_8002FCE0(&D_800F4BF0_boneAngles[i], &D_800F47F0_poseMats[i + 1]);
            D_800F47F0_poseMats[i + 1].t[0] = b->x;
            D_800F47F0_poseMats[i + 1].t[1] = b->y;
            D_800F47F0_poseMats[i + 1].t[2] = b->z;
            func_8002FF70(&D_800F47F0_poseMats[b->parent], &D_800F47F0_poseMats[i + 1], &D_800F47F0_poseMats[i + 1]);
            b++;
        }
        mdl->rootTransX = D_800F47F0_poseMats[1].t[0];
        mdl->rootTransY = D_800F47F0_poseMats[1].t[1];
        mdl->rootTransZ = D_800F47F0_poseMats[1].t[2];
    }
    if (flags & 1) {
        c = mdl->bones;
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
