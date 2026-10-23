// anim.c: matrices and skeletal animation, first part: rotation and direction matrices, decoding and
// blending packed animation frames, 0x80014770-0x800154FC, Matrix_RotateY .. Anim_BlendFramePtrs in
// address order. The link layout shows one original file from Matrix_RotateY to Matrix_Copy
// (0x80014770-0x80015F88; nop padding on both sides: 3 words after Sony's ratan2, 2 before
// Model_CopyNthFace at 0x80015F90; no data on either side, and nothing decides whether the change from
// Matrix_* to Anim_* at 0x80014D90 is a second file); it is split in two only because no single
// assembler setting of this build reproduces both halves: Anim_SampleTable and Anim_SampleEntry need
// GNU as, Model_GetRootTrans needs MASPSX. The rest is anim_tail.c. Both halves use 2.8.1 -O2 -G0.
#include "ctx.h"

// The model header as the animation code reads it.
typedef struct {
    s32 unk0;
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
    u16 unk6;
} AnimModelHdr;

// A bone record (12 bytes): the root bone's offset is written from the frame's translation word.
typedef struct {
    s32 unk0;
    s16 x;                              // bone offset x
    s16 y;                              // bone offset y
    s16 z;                              // bone offset z
    s16 parent;                         // parent bone index
} AnimBone;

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
    AnimModelHdr *model;                // model header (bone count at +4)
    s32 colours;                        // header + 0xC: CVECTOR colours lit by Model_Draw
    s32 prims;                          // polygon list walked by Model_EmitPrims
    AnimBone *bones;                    // bone records (12 bytes: vertex count/start, x, y, z, parent)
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
