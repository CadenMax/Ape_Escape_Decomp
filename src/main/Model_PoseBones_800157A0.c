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
    ModelHdr *unk0;
    u8 pad4[8];
    Bone *unkC;
    u8 pad10[4];
    MATRIX *unk14;
    Anim *unk18;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 pad22[2];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
} Model;

extern MATRIX D_800F47F0_poseMats[];
extern MATRIX D_800E7980_viewMatrix;

extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);

// Builds a model's bone matrices for its current animation frame (+0x5C):
// per-bone rotation (type 1) and translation (type 2) keys, identity where a bone
// has none; bone 0 is placed at the model position (+0x24) in view space.
void Model_PoseBones_800157A0(Model *arg0, s32 flags) {
    SVECTOR r;
    VECTOR s;
    Anim *a;
    MATRIX *m;
    s32 n;
    Bone *b;
    Key *k;
    Packed *d;
    s32 i;

    a = arg0->unk18;
    k = a->keys;
    d = (Packed *)k + a->count * (arg0->unk5C + 1);
    m = arg0->unk14;
    n = arg0->unk0->unk4;
    b = arg0->unkC;
    m->t[0] = arg0->unk24;
    m->t[1] = arg0->unk28;
    m->t[2] = arg0->unk2C;
    D_800F47F0_poseMats[0] = *m;
    func_8002FF70(&D_800E7980_viewMatrix, m, m);
    for (i = 0; i < n; i++) {
        if (k->bone == i + 1 && k->type == 1) {
            r.vx = d->x * 4;
            r.vy = d->y * 4;
            r.vz = d->z * 4;
            func_8002FCE0(&r, &m[i + 1]);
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
            func_80030E80(&m[i + 1], &s);
            k++;
            d++;
        }
        if (flags & 2) {
            func_8002FF70(&D_800F47F0_poseMats[b->parent], &m[i + 1], &D_800F47F0_poseMats[i + 1]);
        }
        func_8002FF70(&m[b->parent], &m[i + 1], &m[i + 1]);
        b++;
    }
    arg0->unk1C = D_800F47F0_poseMats[1].t[0];
    arg0->unk1E = D_800F47F0_poseMats[1].t[1];
    arg0->unk20 = D_800F47F0_poseMats[1].t[2];
}
