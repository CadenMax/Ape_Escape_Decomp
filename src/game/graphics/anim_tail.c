// anim_tail.c: matrices and skeletal animation, the tail of their original file (anim.c): the root
// translation, bone matrices for a pose, binding a model's data words from its header (skinned, wide,
// rigid, room models) and the light mode, 0x800154FC-0x80015F88, Model_GetRootTrans .. Matrix_Copy in
// address order. The link layout shows one original file from Matrix_RotateY at 0x80014770 to here
// (nop padding on both sides: 3 words after Sony's ratan2, 2 before Model_CopyNthFace at 0x80015F90, no
// boundary in between); it is split in two only because no single assembler setting of this build
// reproduces both halves: Model_GetRootTrans needs MASPSX (it built alone with 2.7.2 -O2 -G8 MASPSX and
// builds the same with 2.8.1), Anim_SampleTable and Anim_SampleEntry need GNU as. This half builds with
// 2.8.1 -O2 -G0 and MASPSX.
#include "ctx.h"
#include "game.h"

// 8 bytes copied as one unaligned block.
typedef struct {
    u8 data[8];
} Bytes8;

// A model header: the bone count (for a rigid model, the bone it hangs on), the vertex and colour
// counts, then the colour words.
typedef struct {
    s32 unk0;
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices); Model_BindRigid_80015D30: the bone the model hangs on
    u16 vertCount;                      // vertex count (8-byte verts; 16-byte in Model_BindWide / BindAuto with +0xA set)
    u16 colourCount;                    // CVECTOR colour words after the header (+0xC)
    u16 unkA;
    s32 data[1];
} ModelHdr;

// A bone record (12 bytes).
typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    s16 z;
    u16 parent;
} Bone;

// One key of an animation frame: which bone it moves and how.
typedef struct {
    u8 bone;
    u8 pad1;
    u8 type;                            // 1 rotation, 2 translation, 3 scale
    u8 pad3;
} PoseKey;

// An animation: count keys, followed by count packed values per frame.
typedef struct {
    s32 count;
    PoseKey keys[1];
} PoseKeys;

// One packed animation value: three signed fields.
typedef struct {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} PackedXYZ;

// An animated object as Model_BuildBoneMats_80015524 and Model_PoseBones_800157A0 read it.
typedef struct {
    ModelHdr *model;                    // model header (bone count at +4)
    u8 pad4[8];
    Bone *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    u8 pad10[4];
    MATRIX *boneMats;                   // MATRIX * per bone (D_800E9D20_boneMats)
    PoseKeys *animData;                 // animation frames
    u16 rootTransX;                     // root-bone translation (poseMats[1].t)
    u16 rootTransY;                     // root-bone translation (poseMats[1].t)
    u16 rootTransZ;                     // root-bone translation (poseMats[1].t)
    u8 pad22[2];
    s32 posX;                           // position (bone 0 matrix translation)
    s32 posY;                           // position (bone 0 matrix translation)
    s32 posZ;                           // position (bone 0 matrix translation)
    u8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
} PosedModel;

// The model words of an object as Model_Bind_80015AE0 and its variants fill them in from a model header.
typedef struct {
    ModelHdr *model;                    // model header (bone count at +4)
    void *colours;                      // header + 0xC: CVECTOR colours lit by Model_Draw
    void *prims;                        // polygon list walked by Model_EmitPrims
    void *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    u8 *verts;                          // vertex array (8 bytes per vertex; 16 for Model_BindWide)
    void *boneMats;                     // MATRIX * per bone (D_800E9D20_boneMats)
} BoundModel;

// A rigid model's words as Model_BindRigid_80015D30 fills them in (GadgetModel's layout).
typedef struct {
    ModelHdr *model;                    // GadgetModel.model
    char *colours;                      // GadgetModel.colours
    char *prims;                        // GadgetModel.prims
    char *verts;                        // GadgetModel.verts
} RigidModel;

// A room model header.
typedef struct {
    u32 flags;
    u8 pad4[0xC];
    u16 vertsOfs;                       // word offset of the vertex array from the header
    u8 pad12[2];
    u16 primsOfs;                       // word offset of the primitive list from the header
} RoomModelHdr;

// A placed room model (RoomModel, include/roommodel.h) with its header typed.
typedef struct {
    RoomModelHdr *model;                // RoomModel.model (include/roommodel.h:10)
    void *colors;                       // RoomModel.colors (include/roommodel.h:11)
    void *prims;                        // RoomModel.prims (include/roommodel.h:12)
    void *verts;                        // RoomModel.verts (include/roommodel.h:13)
    u8 pad10[8];
    s16 frame;                          // RoomModel.frame (include/roommodel.h:18)
    u16 animFlags;                      // RoomModel.animFlags (include/roommodel.h:19)
} BoundRoomModel;

// An entry of Game.modelTable.
typedef struct {
    u8 pad00[4];
    u16 hdrOfs;                         // word offset of the model header in Game.modelTable
} ModelTableEntry;

extern MATRIX D_800F47F0_poseMats[];
extern SVECTOR D_800F4BF0_boneAngles[];
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E9D20_boneMats;
extern Game D_800EC410_game;
extern MATRIX D_800EC0B0_lightColor;
extern MATRIX D_800E79A0_lightColorSaved;

void Matrix_Copy_80015F44(void *a0, void *a1);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void SetBackColor(s32 arg0, s32 arg1, s32 arg2);
extern void SetColorMatrix(MATRIX *m);

// ---- Bones ---------------------------------------------------------------

// Copies the 8 bytes at +0x1C: the x/y/z translation of bone 1 (poseMats[1]) that Model_PoseBones stores there, plus pad.
void Model_GetRootTrans_800154FC(u8 *mdl, Bytes8 *out) {
    *out = *(Bytes8 *)(mdl + 0x1C);
}

void Model_BuildBoneMats_80015524(PosedModel *mdl, s32 flags) {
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
            RotMatrixZYX(&D_800F4BF0_boneAngles[i], &D_800F47F0_poseMats[i + 1]);
            D_800F47F0_poseMats[i + 1].t[0] = b->x;
            D_800F47F0_poseMats[i + 1].t[1] = b->y;
            D_800F47F0_poseMats[i + 1].t[2] = b->z;
            CompMatrix(&D_800F47F0_poseMats[b->parent], &D_800F47F0_poseMats[i + 1], &D_800F47F0_poseMats[i + 1]);
            b++;
        }

        mdl->rootTransX = D_800F47F0_poseMats[1].t[0];
        mdl->rootTransY = D_800F47F0_poseMats[1].t[1];
        mdl->rootTransZ = D_800F47F0_poseMats[1].t[2];
    }

    if (flags & 1) {
        c = mdl->bones;
        CompMatrix(&D_800E7980_viewMatrix, m, m);

        for (i = 0; i < n; i++) {
            RotMatrixZYX(&D_800F4BF0_boneAngles[i], &m[i + 1]);
            m[i + 1].t[0] = c->x;
            m[i + 1].t[1] = c->y;
            m[i + 1].t[2] = c->z;
            CompMatrix(&m[c->parent], &m[i + 1], &m[i + 1]);
            c++;
        }
    }
}

// Builds a model's bone matrices for its current animation frame (+0x5C):
// per-bone rotation (type 1, identity if none), translation (type 2, else the bone's rest
// offset) and scale (type 3) keys; with flags & 2 also the model-space D_800F47F0_poseMats.
// bone 0 is placed at the model position (+0x24) in view space.
void Model_PoseBones_800157A0(PosedModel *mdl, s32 flags) {
    SVECTOR r;
    VECTOR s;
    PoseKeys *a;
    MATRIX *m;
    s32 n;
    Bone *b;
    PoseKey *k;
    PackedXYZ *d;
    s32 i;

    a = mdl->animData;
    k = a->keys;
    d = (PackedXYZ *)k + a->count * (mdl->animFrame + 1);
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

// ---- Binding model data --------------------------------------------------

void Model_Bind_80015AE0(BoundModel *o, u8 *p) {
    ModelHdr *h = (ModelHdr *)p;
    o->model = (ModelHdr *)p;
    o->bones = p + (h->colourCount * 4 + 0xC);
    p += (o->model->colourCount + o->model->boneCount * 3) * 4 + 0xC;
    o->verts = p;
    o->prims = p + o->model->vertCount * 8;
    o->colours = o->model->data;
    o->boneMats = &D_800E9D20_boneMats;
}

void Model_BindWide_80015B50(BoundModel *o, u8 *p) {
    ModelHdr *h = (ModelHdr *)p;
    o->model = (ModelHdr *)p;
    o->bones = p + (h->colourCount * 4 + 0xC);
    p += (o->model->colourCount + o->model->boneCount * 3) * 4 + 0xC;
    o->verts = p;
    o->prims = p + o->model->vertCount * 16;
    o->colours = o->model->data;
    o->boneMats = &D_800E9D20_boneMats;
}

void Model_BindAuto_80015BC0(BoundModel *o, u8 *p) {
    ModelHdr *h = (ModelHdr *)p;
    o->model = (ModelHdr *)p;
    o->bones = p + (h->colourCount * 4 + 0xC);
    p += (o->model->colourCount + o->model->boneCount * 3) * 4 + 0xC;
    o->verts = p;
    o->colours = o->model->data;

    if (o->model->unkA != 0) {
        o->prims = o->verts + o->model->vertCount * 16;
    } else {
        o->prims = o->verts + o->model->vertCount * 8;
    }

    o->boneMats = &D_800E9D20_boneMats;
}

void RoomModel_Bind_80015C54(BoundRoomModel *rm, RoomModelHdr *hdr) {
    u32 f;

    rm->model = hdr;
    f = rm->model->flags;
    if (!(f & 0xF0)) {
        rm->colors = (u8 *)rm->model + 0x18;
        rm->verts = (u32 *)rm->model + rm->model->vertsOfs;
        rm->prims = (u32 *)rm->model + rm->model->primsOfs;

        if (f & 0x300000) {
            rm->frame = 0;
            rm->animFlags = 0;

            if (f & 0x4000) {
                rm->animFlags = 1;
            }

            if (f & 0x8000) {
                rm->animFlags |= 2;
            }
        }
    }
}

void RoomModel_BindFromTable_80015CE8(s32 rm, s32 idx) {
    idx = ((ModelTableEntry *)((u8 *)D_800EC410_game.modelTable + idx * 4))->hdrOfs;
    RoomModel_Bind_80015C54((BoundRoomModel *)rm, (RoomModelHdr *)((u8 *)D_800EC410_game.modelTable + idx * 4));
}

void Model_BindRigid_80015D30(RigidModel *out, ModelHdr *hdr) {
    ModelHdr *old;

    out->model = hdr;
    out->prims = (char *)hdr + ((hdr->vertCount * 2 + hdr->colourCount) * 4 + 0xC);
    old = hdr;
    hdr = (ModelHdr *)((char *)hdr + (hdr->colourCount * 4 + 0xC));
    out->colours = (char *)old + 0xC;
    out->verts = (char *)hdr;
}

// ---- Light and matrix copy -----------------------------------------------

void Light_SetMode_80015D78(s32 mode, s16 r, s16 g, s16 b) {
    switch (mode) {
    case 0:
        SetBackColor(0, 0, 0);
        D_800EC0B0_lightColor.m[0][0] = 0x1000;
        D_800EC0B0_lightColor.m[1][0] = 0x1000;
        D_800EC0B0_lightColor.m[2][0] = 0x1000;
        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        SetColorMatrix(&D_800EC0B0_lightColor);
        break;
    case 1:
        SetBackColor(0, 0, 0);

        if ((D_800EC410_game.cameraArea >> 12) == mode) {
            D_800EC0B0_lightColor.m[0][0] = 0xAAA;
            D_800EC0B0_lightColor.m[1][0] = 0xAAA;
            D_800EC0B0_lightColor.m[2][0] = 0x1000;
        } else {
            D_800EC0B0_lightColor.m[0][0] = 0x1000;
            D_800EC0B0_lightColor.m[1][0] = 0x1000;
            D_800EC0B0_lightColor.m[2][0] = 0x1000;
        }

        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        SetColorMatrix(&D_800EC0B0_lightColor);
        break;
    case 2:
        Matrix_Copy_80015F44(&D_800E79A0_lightColorSaved, &D_800EC0B0_lightColor);
        SetBackColor(0, 0, 0);
        D_800EC0B0_lightColor.m[0][0] = r;
        D_800EC0B0_lightColor.m[1][0] = g;
        D_800EC0B0_lightColor.m[2][0] = b;
        D_800EC0B0_lightColor.m[0][1] = 0x1000;
        D_800EC0B0_lightColor.m[1][1] = 0x1000;
        D_800EC0B0_lightColor.m[2][1] = 0x1000;
        D_800EC0B0_lightColor.m[0][2] = 0;
        D_800EC0B0_lightColor.m[1][2] = 0;
        D_800EC0B0_lightColor.m[2][2] = 0;
        SetColorMatrix(&D_800EC0B0_lightColor);
        break;
    case 3:
        Matrix_Copy_80015F44(&D_800EC0B0_lightColor, &D_800E79A0_lightColorSaved);
        SetColorMatrix(&D_800E79A0_lightColorSaved);
        break;
    }
}

// Matrix_Copy_80015F44 - verified byte-identical
void Matrix_Copy_80015F44(void *a0, void *a1) {
    int v0, v1, a2;

    v0 = *(int *)a1;
    v1 = *((int *)a1 + 1);
    a2 = *((int *)a1 + 2);

    *(int *)a0 = v0;
    *((int *)a0 + 1) = v1;
    *((int *)a0 + 2) = a2;

    v0 = *((int *)a1 + 3);
    v1 = *((int *)a1 + 4);

    *((int *)a0 + 3) = v0;
    *((int *)a0 + 4) = v1;

    v0 = *((int *)a1 + 5);
    v1 = *((int *)a1 + 6);
    a2 = *((int *)a1 + 7);

    *((int *)a0 + 5) = v0;
    *((int *)a0 + 6) = v1;
    *((int *)a0 + 7) = a2;
}
