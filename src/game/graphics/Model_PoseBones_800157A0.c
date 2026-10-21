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
    u8 bone;
    u8 pad1;
    u8 type;
    u8 pad3;
} Key;

typedef struct {
    s32 count;
    Key keys[1];
} Anim;

typedef struct {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} Packed;

typedef struct {
    ModelHdr *model;                    // model header (bone count at +4)
    u8 pad4[8];
    Bone *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    u8 pad10[4];
    MATRIX *boneMats;                   // MATRIX * per bone (D_800E9D20_boneMats)
    Anim *animData;                     // animation frames
    u16 rootTransX;                     // root-bone translation (poseMats[1].t)
    u16 rootTransY;                     // root-bone translation (poseMats[1].t)
    u16 rootTransZ;                     // root-bone translation (poseMats[1].t)
    u8 pad22[2];
    s32 posX;                           // position (bone 0 matrix translation)
    s32 posY;                           // position (bone 0 matrix translation)
    s32 posZ;                           // position (bone 0 matrix translation)
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
} Model;

extern MATRIX D_800F47F0_poseMats[];
extern MATRIX D_800E7980_viewMatrix;

extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);

// Builds a model's bone matrices for its current animation frame (+0x5C):
// per-bone rotation (type 1, identity if none), translation (type 2, else the bone's rest
// offset) and scale (type 3) keys; with flags & 2 also the model-space D_800F47F0_poseMats.
// bone 0 is placed at the model position (+0x24) in view space.
void Model_PoseBones_800157A0(Model *mdl, s32 flags) {
    SVECTOR r;
    VECTOR s;
    Anim *a;
    MATRIX *m;
    s32 n;
    Bone *b;
    Key *k;
    Packed *d;
    s32 i;

    a = mdl->animData;
    k = a->keys;
    d = (Packed *)k + a->count * (mdl->animFrame + 1);
    m = mdl->boneMats;
    n = mdl->model->boneCount;
    b = mdl->bones;
    m->t[0] = mdl->posX;
    m->t[1] = mdl->posY;
    m->t[2] = mdl->posZ;
    D_800F47F0_poseMats[0] = *m;
    CompMatrix(&D_800E7980_viewMatrix, m, m);

    for (i = 0; i < n; i++) {
        if (k->bone == i + 1 && k->type == 1) {
            r.vx = d->x * 4;
            r.vy = d->y * 4;
            r.vz = d->z * 4;
            RotMatrixZYX(&r, &m[i + 1]);
            k++;
            d++;
        } else {
            Matrix_Identity_8004639C(&m[i + 1]);
        }

        if (k->bone == i + 1 && k->type == 2) {
            m[i + 1].t[0] = d->x;
            m[i + 1].t[1] = d->y;
            m[i + 1].t[2] = d->z;
            k++;
            d++;
        } else {
            m[i + 1].t[0] = b->x;
            m[i + 1].t[1] = b->y;
            m[i + 1].t[2] = b->z;
        }

        if (k->bone == i + 1 && k->type == 3) {
            s.vx = d->x << 4;
            s.vy = d->y << 4;
            s.vz = d->z << 4;
            ScaleMatrix(&m[i + 1], &s);
            k++;
            d++;
        }

        if (flags & 2) {
            CompMatrix(&D_800F47F0_poseMats[b->parent], &m[i + 1], &D_800F47F0_poseMats[i + 1]);
        }

        CompMatrix(&m[b->parent], &m[i + 1], &m[i + 1]);
        b++;
    }

    mdl->rootTransX = D_800F47F0_poseMats[1].t[0];
    mdl->rootTransY = D_800F47F0_poseMats[1].t[1];
    mdl->rootTransZ = D_800F47F0_poseMats[1].t[2];
}
