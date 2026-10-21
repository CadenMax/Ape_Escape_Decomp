#include "ctx.h"

typedef struct Packed {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} Packed;

typedef struct Header {
    s16 unk0;
    s16 unk2;
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
} Header;

typedef struct Frame {
    s32 unk0;
    s16 x;                              // bone offset x (root bone written from the frame's translation word)
    s16 y;                              // bone offset y (root bone written from the frame's translation word)
    s16 z;                              // bone offset z (root bone written from the frame's translation word)
} Frame;

typedef struct MainStruct {
    Header *model;                      // model header (bone count at +4)
    s32 colours;                        // header + 0xC: CVECTOR colours lit by Model_Draw
    s32 prims;                          // polygon list walked by Model_EmitPrims
    Frame *bones;                       // bone records (12 bytes: vertex count/start, x, y, z, parent)
} MainStruct;

extern SVECTOR D_800F4BF0_boneAngles[];

void Anim_BlendFramePtrs_8001528C(MainStruct *anim, Packed *p1, Packed *p2, s32 t) {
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
