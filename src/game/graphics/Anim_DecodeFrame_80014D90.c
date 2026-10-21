#include "ctx.h"

typedef struct UnkA {
    s32 unk0; // 0x00
    u16 boneCount;                      // bone count (bone records, boneAngles, matrices)
    u16 unk6; // 0x06
} UnkA;

typedef struct UnkB {
    s32 unk0; // 0x00
    s16 x;                              // bone offset x (root bone written from the frame's translation word)
    s16 y;                              // bone offset y (root bone written from the frame's translation word)
    s16 z;                              // bone offset z (root bone written from the frame's translation word)
    s16 parent;                         // parent bone index
} UnkB;

typedef struct Packed {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} Packed;

typedef struct MainStruct {
    UnkA *model;                        // model header (bone count at +4)
    s32 colours;                        // header + 0xC: CVECTOR colours lit by Model_Draw
    s32 prims;                          // polygon list walked by Model_EmitPrims
    UnkB *bones;                        // bone records (12 bytes: vertex count/start, x, y, z, parent)
    s32 verts;                          // vertex array (8 bytes per vertex; 16 for Model_BindWide)
    s32 boneMats;                       // MATRIX * per bone (D_800E9D20_boneMats)
    Packed *animData;                   // animation frames
    s32 unk1C[16]; // 0x1C
    u16 animFrame;                      // current animation frame
    u16 state;                          // Player.state (all callers pass &D_800EC2A0_player); unused here
} MainStruct;

extern SVECTOR D_800F4BF0_boneAngles[];

void Anim_DecodeFrame_80014D90(MainStruct *anim) {
    Packed *p;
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
