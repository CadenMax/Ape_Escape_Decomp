#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

typedef struct Obj80071180 {
    u8 unk00[0x20];
    Vec4s rot;                          // 0x20
    Vec4s rotVel;                       // 0x28
    s16 posX;                           // 0x30
    s16 posY;                           // 0x32
    s16 posZ;                           // 0x34
    s16 velX;                           // 0x36
    s16 velY;                           // 0x38
    s16 velZ;                           // 0x3A
    u8 state;                           // 0x3C 3 at spawn, -1 per ground bounce, 0 = free (Debris.state)
    u8 timer;                           // 0x3D
    s16 groundY;                        // 0x3E Ground_GetHeight_80043420 at spawn
    s16 index;                          // 0x40 room model index
    s16 unk42;
} Obj80071180;

typedef struct Tbl80071180 {
    s16 offX;                           // 0x00 offset from the spawn point
    s16 offY;                           // 0x02
    s16 offZ;                           // 0x04
    s16 scaleX;                         // 0x06 Matrix_FromScale_800147F0 scale
    s16 scaleY;                         // 0x08
    s16 scaleZ;                         // 0x0A
} Tbl80071180;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern u8 D_800B213D_debrisNext;
extern Tbl80071180 D_800B2140_debrisPieces[];
extern Obj80071180 D_800BB9E0_debris[];

void Effect_SpawnDebris_80071180(Vec3s *pos, s32 model) {
    Vec3s scale;
    Obj80071180 *p;
    s32 groundY;
    s32 i;

    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);
    i = 0;
    p = D_800BB9E0_debris;
    do {
        p->state = 3;
        p->timer = 0;
        p->posX = pos->x + D_800B2140_debrisPieces[i].offX;
        p->posY = pos->y + D_800B2140_debrisPieces[i].offY;
        p->posZ = pos->z + D_800B2140_debrisPieces[i].offZ;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->velX = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->velY = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x5A;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->velZ = ((D_800AE9D2_rand2 >> 8) & 0x3F) - 0x20;
        p->groundY = groundY;
        p->index = model;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->rotVel.x = (D_800AE9D0_rand1 >> 8) - 0x80;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        p->rotVel.y = (D_800AE9D2_rand2 >> 8) - 0x80;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->rotVel.z = (D_800AE9D0_rand1 >> 8) - 0x80;
        p->rot = p->rotVel;
        scale.x = D_800B2140_debrisPieces[i].scaleX;
        scale.y = D_800B2140_debrisPieces[i].scaleY;
        scale.z = D_800B2140_debrisPieces[i].scaleZ;
        Matrix_FromScale_800147F0(&scale, p);
        // advanced but never used to pick the slot: slots 0-5 are always the ones filled
        D_800B213D_debrisNext = (D_800B213D_debrisNext + 1) % 12;
        i++;
        p++;
    } while (i < 6);
}
