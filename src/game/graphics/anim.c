// anim.c: matrices and skeletal animation: rotation and direction matrices, decoding and blending packed
// animation frames, the root translation, bone matrices for a pose, binding a model's data words from its
// header (skinned, wide, rigid, room models) and the light mode, 0x80014770-0x80015F88, Matrix_RotateY ..
// Matrix_Copy in address order. One of the developers' original files, recovered from the link layout
// (nop padding on both sides: 3 words after Sony's ratan2, 2 before Model_CopyNthFace at 0x80015F90, no
// boundary in between; no data on either side, and nothing decides whether the change from Matrix_* to
// Anim_* at 0x80014D90 is a second file). It builds in two parts, because no single assembler setting of
// this build reproduces the whole file: Anim_SampleTable and Anim_SampleEntry need GNU as, and from
// Model_GetRootTrans on the functions need MASPSX (Model_GetRootTrans built alone with 2.7.2 -O2 -G8
// MASPSX and builds the same with 2.8.1). Both parts use 2.8.1 -O2 -G0.
#include "ctx.h"
#include "game.h"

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

// A bone record (12 bytes): the root bone's offset is written from the frame's translation word.
typedef struct {
    u8 pad0[4];
    s16 x;                              // bone offset x
    s16 y;                              // bone offset y
    s16 z;                              // bone offset z
    u16 parent;                         // parent bone index
} Bone;

// One packed animation word: a bone angle (or the root translation) as three signed fields.
typedef struct {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} PackedXYZ;

// An animation of an object's animTable.
typedef struct {
    u16 start;                          // first animFrame of the animation
    u16 end;                            // last animFrame
    u16 framesPerKey;                   // animFrames per animData key: key = (animFrame - start) / framesPerKey, blend = remainder * 0x1000 / framesPerKey
    u16 firstKey;                       // animData key of the animation's first frame
} AnimTableEntry;

// An animated object as these functions read it: the model words every object header starts with
// (include/player.h), the frame being shown and its animation table.
typedef struct {
    ModelHdr *model;                // model header (bone count at +4)
    s32 colours;                        // header + 0xC: CVECTOR colours lit by Model_Draw
    s32 prims;                          // polygon list walked by Model_EmitPrims
    Bone *bones;                    // bone records (12 bytes: vertex count/start, x, y, z, parent)
    s32 verts;                          // vertex array (8 bytes per vertex; 16 for Model_BindWide)
    s32 boneMats;                       // MATRIX * per bone (D_800E9D20_boneMats)
    PackedXYZ *animData;                // animation frames
    s32 unk1C[16];
    u16 animFrame;                      // 0x5C current animation frame
    u16 animId;                         // 0x5E animation id, index into animTable (Player.state when the caller passes &D_800EC2A0_player)
    u8 unk60[0x10C];
    AnimTableEntry *animTable;          // 0x16C {start, end, ...} per animation id; Anim_SampleEntry_80014F10 takes its entry as an argument instead
} AnimModel;

extern SVECTOR D_800F4BF0_boneAngles[];

void Anim_BlendFrames_80014FC0(AnimModel *anim, s32 frameA, s32 frameB, s32 t);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void MulMatrix(MATRIX *, MATRIX *);
extern void VectorNormalSS(void *, void *);

// ---- Matrices ------------------------------------------------------------

void Matrix_RotateY_80014770(s32 angle, MATRIX *out) {
    MATRIX mtx;

    mtx.m[0][0] = rcos(angle);
    mtx.m[0][1] = 0;
    mtx.m[0][2] = -rsin(angle);
    mtx.m[1][0] = 0;
    mtx.m[1][1] = 0x1000;
    mtx.m[1][2] = 0;
    mtx.m[2][0] = rsin(angle);
    mtx.m[2][1] = 0;
    mtx.m[2][2] = rcos(angle);
    MulMatrix(out, &mtx);
}

// Matrix_FromScale_800147F0 - verified byte-identical
void Matrix_FromScale_800147F0(unsigned short *in, unsigned short *out) {
    out[0] = in[0];
    out[1] = 0;
    out[2] = 0;
    out[4] = in[1];
    out[3] = 0;
    out[5] = 0;
    out[8] = in[2];
    out[6] = 0;
    out[7] = 0;
}

void Matrix_FromDirXZ_80014824(u16 *dir, u16 *m) {
    u16 temp;
    u16 temp2;

    temp = -dir[2];
    m[8] = temp;
    m[0] = temp;
    m[2] = -dir[0];
    temp2 = dir[0];
    m[4] = 0x1000;
    m[7] = 0;
    m[5] = 0;
    m[3] = 0;
    m[1] = 0;
    m[6] = temp2;
}

void Matrix_FromDir_8001486C(SVECTOR *dir, MATRIX *m) {
    SVECTOR c;
    SVECTOR b;
    SVECTOR a;

    VectorNormalSS(dir, &a);
    a.vx = -a.vx;
    a.vy = -a.vy;
    a.vz = -a.vz;
    if (a.vx == 0 && a.vz == 0) {
        b.vy = 0;
        b.vx = 0;
        b.vz = 0x1000;
    } else {
        b.vz = 0;
        b.vx = 0;
        b.vy = 0x1000;
    }

    c.vx = ((b.vy * a.vz) - (b.vz * a.vy)) / 4096;
    c.vy = ((b.vz * a.vx) - (b.vx * a.vz)) / 4096;
    c.vz = ((b.vx * a.vy) - (b.vy * a.vx)) / 4096;
    VectorNormalSS(&c, &c);
    b.vx = ((a.vy * c.vz) - (a.vz * c.vy)) / 4096;
    b.vy = ((a.vz * c.vx) - (a.vx * c.vz)) / 4096;
    b.vz = ((a.vx * c.vy) - (a.vy * c.vx)) / 4096;
    m->m[0][0] = c.vx;
    m->m[1][0] = c.vy;
    m->m[2][0] = c.vz;
    m->m[0][1] = b.vx;
    m->m[1][1] = b.vy;
    m->m[2][1] = b.vz;
    m->m[0][2] = a.vx;
    m->m[1][2] = a.vy;
    m->m[2][2] = a.vz;
}

// Builds a rotation matrix from a facing direction (Z column, negated) and a Y-axis vector (Y column); mode
// 0 re-derives the facing, mode 1 the Y axis, to keep them perpendicular. Was Matrix_FromDirUp: the Y axis
// points world-DOWN at rest (y grows down) - in game, holding Spike's at (0,-0x1000,0) draws him upside down.
void Matrix_FromDirYAxis_80014AA4(s32 *dir, s32 *up, MATRIX *m, s32 mode) {
    SVECTOR c;
    SVECTOR b;
    SVECTOR a;

    VectorNormalSS(dir, &a);
    VectorNormalSS(up, &b);
    a.vx = -a.vx;
    a.vy = -a.vy;
    a.vz = -a.vz;
    c.vx = ((b.vy * a.vz) - (b.vz * a.vy)) / 4096;
    c.vy = ((b.vz * a.vx) - (b.vx * a.vz)) / 4096;
    c.vz = ((b.vx * a.vy) - (b.vy * a.vx)) / 4096;
    VectorNormalSS(&c, &c);

    switch (mode) {
    case 0:
        a.vx = ((c.vy * b.vz) - (c.vz * b.vy)) / 4096;
        a.vy = ((c.vz * b.vx) - (c.vx * b.vz)) / 4096;
        a.vz = ((c.vx * b.vy) - (c.vy * b.vx)) / 4096;
        break;
    case 1:
        b.vx = ((a.vy * c.vz) - (a.vz * c.vy)) / 4096;
        b.vy = ((a.vz * c.vx) - (a.vx * c.vz)) / 4096;
        b.vz = ((a.vx * c.vy) - (a.vy * c.vx)) / 4096;
        break;
    }

    m->m[0][0] = c.vx;
    m->m[1][0] = c.vy;
    m->m[2][0] = c.vz;
    m->m[0][1] = b.vx;
    m->m[1][1] = b.vy;
    m->m[2][1] = b.vz;
    m->m[0][2] = a.vx;
    m->m[1][2] = a.vy;
    m->m[2][2] = a.vz;
}

// ---- Animation frames ----------------------------------------------------

void Anim_DecodeFrame_80014D90(AnimModel *anim) {
    PackedXYZ *p;
    s32 i;
    u16 count;

    count = anim->model->boneCount;
    p = anim->animData + (count + 2) * anim->animFrame;

    for (i = 0; i < count; i++) {
        D_800F4BF0_boneAngles[i].vx = p[i + 2].x * 4;
        D_800F4BF0_boneAngles[i].vy = p[i + 2].y * 4;
        D_800F4BF0_boneAngles[i].vz = p[i + 2].z * 4;
    }

    anim->bones->x = p[1].x;
    anim->bones->z = p[1].z;
    anim->bones->y = p[1].y;
}

void Anim_SampleTable_80014E54(AnimModel *anim) {
    AnimTableEntry *entry;
    s32 time;
    s32 total;
    s32 frac;

    entry = &anim->animTable[anim->animId];
    time = anim->animFrame - entry->start;
    total = (time << 12) / entry->framesPerKey;
    frac = total;

    if (total < 0) {
        frac = total + 0xFFF;
    }

    time = (time / entry->framesPerKey) + entry->firstKey;
    Anim_BlendFrames_80014FC0(anim, time, time + 1, total - ((frac >> 12) << 12));
}

void Anim_SampleEntry_80014F10(AnimModel *anim, AnimTableEntry *e) {
    AnimTableEntry *entry = e;
    s32 time;
    s32 total;
    s32 frac;

    time = anim->animFrame - entry->start;
    total = (time << 12) / entry->framesPerKey;
    frac = total;

    if (total < 0) {
        frac = total + 0xFFF;
    }

    time = (time / entry->framesPerKey) + entry->firstKey;
    Anim_BlendFrames_80014FC0(anim, time, time + 1, total - ((frac >> 12) << 12));
}

void Anim_BlendFrames_80014FC0(AnimModel *anim, s32 frameA, s32 frameB, s32 t) {
    PackedXYZ *p1;
    PackedXYZ *p2;
    s32 i;
    s32 a;
    s32 b;
    s32 count;

    count = anim->model->boneCount;
    p1 = anim->animData + (count + 2) * frameA;
    p2 = anim->animData + (count + 2) * frameB;

    for (i = 0; i < count; i++) {
        a = p1[i + 2].x * 4;
        b = p2[i + 2].x * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vx = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].y * 4;
        b = p2[i + 2].y * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vy = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].z * 4;
        b = p2[i + 2].z * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vz = (a * (0x1000 - t) + b * t) / 0x1000;
    }

    anim->bones->x = (p1[1].x * (0x1000 - t) + p2[1].x * t) / 0x1000;
    anim->bones->z = (p1[1].z * (0x1000 - t) + p2[1].z * t) / 0x1000;
    anim->bones->y = (p1[1].y * (0x1000 - t) + p2[1].y * t) / 0x1000;
}

// Anim_FramePtr_80015260 - verified byte-identical
int *Anim_FramePtr_80015260(void **a0, int i) {
    unsigned short *p = a0[0];
    return (int *)a0[6] + (p[2] + 2) * i;
}

void Anim_BlendFramePtrs_8001528C(AnimModel *anim, PackedXYZ *p1, PackedXYZ *p2, s32 t) {
    s32 i;
    s32 count;
    s32 a;
    s32 b;

    count = anim->model->boneCount;
    for (i = 0; i < count; i++) {
        a = p1[i + 2].x * 4;
        b = p2[i + 2].x * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vx = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].y * 4;
        b = p2[i + 2].y * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vy = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].z * 4;
        b = p2[i + 2].z * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }

        D_800F4BF0_boneAngles[i].vz = (a * (0x1000 - t) + b * t) / 0x1000;
    }

    anim->bones->x = (p1[1].x * (0x1000 - t) + p2[1].x * t) / 0x1000;
    anim->bones->z = (p1[1].z * (0x1000 - t) + p2[1].z * t) / 0x1000;
    anim->bones->y = (p1[1].y * (0x1000 - t) + p2[1].y * t) / 0x1000;
}

// ---- Bones ---------------------------------------------------------------

// 8 bytes copied as one unaligned block.
typedef struct {
    u8 data[8];
} Bytes8;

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
