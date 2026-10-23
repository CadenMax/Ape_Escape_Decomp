// collision_part3.c: the third part of collision.c: querying the surface under a point,
// 0x80078CFC-0x80079328, Collision_QuerySurface. The link layout shows one original file from
// Ground_CountQuery at 0x80071D80 to Collision_ShapeFilter (0x80071D80-0x80079B68; nop padding on both
// sides: 1 word after MessageObj_DrawAll, 2 before Transition_Update at 0x80079B70, no boundary in between;
// its rodata D_800A5E00_strCollisionSetError .. starts on a 16-byte boundary and ends in 12 bytes of
// padding before D_800A5FB0, and its data D_800B2190_collisionProbes .. and bss D_800BBE60_collisionNodes
// .. start on 16-byte boundaries); it is split in four only because no single compiler setting of this
// build reproduces all of it: Collision_Update, several shape tests and Collision_FindObjUnder need
// -mhard-float (the loop-invariant hoisting pin), Item_Collect needs the first scheduling pass off
// (-fno-schedule-insns) and Collision_QuerySurface the default register count. All four parts use GNU as.
// This part builds with 2.8.1 -O2 -G0.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"

// A ground node (floor grid) as Collision_QuerySurface_80078CFC reads it.
typedef struct {
    u8 pad0[0xC];
    u16 colFlags;                       // 0x0C collision flags
    s16 surface;                        // 0x0E surface code
    u8 pad10[2];
    s16 shape;                          // 0x12 shape word
} GroundNode;

// A collision probe of D_800B2190_collisionProbes: a point and the ground node under it.
typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
    GroundNode *node;                   // 0x0C the floor node found under the probe, 0 = none
} CollisionProbe;

// A shape test of D_800B21C0_gridShapeFns / D_800B21E8_objShapeFns.
typedef s32 (*ShapeTestFn)(void *, s32 *, s32 *);

extern CollisionProbe *D_800B2190_collisionProbes;
extern s32 *D_800B2194_collisionPos;
extern RoomObj *D_800B219C_collisionObj;
extern u8 *D_800B21A0_collisionSkip;
extern ShapeTestFn D_800B21C0_gridShapeFns[];
extern ShapeTestFn D_800B21E8_objShapeFns[];
extern Game D_800EC410_game;

extern s32 Collision_ShapeFilter_80079A88(s32, s16);
extern s32 Collision_MemoIsNew_800723E0(s32, void *);
extern void Collision_MemoAdd_80072394(s32, void *);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);

s32 Collision_QuerySurface_80078CFC(u32 queryCode, s32 *pos, s16 *hit) {
    s16 *q = (s16 *)0x1F8003F0;
    s32 *d = (s32 *)0x1F800114;
    s32 *r = (s32 *)0x1F800124;
    s16 i;
    s32 res;
    Game *g;
    u32 k;
    u16 k2;
    s32 mode;

    mode = queryCode >> 16;
    res = -1;
    D_800B2194_collisionPos[0] = pos[0];
    D_800B2194_collisionPos[1] = pos[1];
    D_800B2194_collisionPos[2] = pos[2];
    *hit = 0;
    d[0] = pos[3];
    d[2] = pos[4];

    for (i = 7; i >= 0; i--) {
        if (D_800B2190_collisionProbes[i].node == 0) {
            continue;
        }

        d[1] = D_800B2190_collisionProbes[i].node->shape;
        k = (u16)D_800B2190_collisionProbes[i].node->shape;
        r[0] = 0;
        r[5] = 0;
        r[4] = 0;
        r[3] = 0;
        r[2] = 0;
        r[1] = 0;
        if (D_800B21C0_gridShapeFns[k >> 12](&D_800B2190_collisionProbes[i], d, r) == 0) {
            continue;
        }

        if (mode == 2 && (D_800B2190_collisionProbes[i].node->colFlags & 0x2000)) {
            continue;
        }

        if (Collision_ShapeFilter_80079A88(D_800B2190_collisionProbes[i].node->shape, D_800B2190_collisionProbes[i].node->colFlags & 0x8000) == 0) {
            continue;
        }

        res = D_800B2190_collisionProbes[i].node->surface;

        if (mode != 0 && Collision_MemoIsNew_800723E0(1, D_800B2190_collisionProbes[i].node) == 0) {
            continue;
        }

        *hit = 1;

        if (mode != 0) {
            Collision_MemoAdd_80072394(1, D_800B2190_collisionProbes[i].node);
        }
    }

    g = &D_800EC410_game;
    for (i = g->roomObjCount - 1; i >= 0; i--) {
        if (D_800B21A0_collisionSkip[i] != 0) {
            continue;
        }

        *D_800B219C_collisionObj = g->roomObjs[i];
        d[1] = (u16)D_800B219C_collisionObj->shape;
        k2 = D_800B219C_collisionObj->shape;
        r[0] = 0;
        r[5] = 0;
        r[4] = 0;
        r[3] = 0;
        r[2] = 0;
        r[1] = 0;
        if (D_800B21E8_objShapeFns[(k2 & 0xF000) >> 12](D_800B219C_collisionObj, d, r) == 0) {
            continue;
        }

        if (Collision_ShapeFilter_80079A88(((s16)D_800B219C_collisionObj->shape), D_800B219C_collisionObj->colFlags & 0x8000) == 0) {
            continue;
        }

        if (mode == 2 && (D_800B219C_collisionObj->colFlags & 0x2000)) {
            continue;
        }

        res = D_800B219C_collisionObj->surface;

        if (mode == 1) {
            if (Collision_MemoIsNew_800723E0(2, &g->roomObjs[i])) {
                *hit = mode;
                Collision_MemoAdd_80072394(2, &g->roomObjs[i]);
                D_800B219C_collisionObj->contact = queryCode;
                g->roomObjs[i] = *D_800B219C_collisionObj;
            }

            if (res == 10) {
                return res;
            }

            continue;
        }

        if ((u16)(mode - 2) < 2) {
            if (Collision_MemoIsNew_800723E0(2, &g->roomObjs[i])) {
                *hit = 1;
                Collision_MemoAdd_80072394(2, &g->roomObjs[i]);
            }
        }

        return res;
    }

    if (res >= 0) {
        return res;
    }

    if (Ground_GetHeight_80043420(pos[0], pos[1] - pos[3], pos[2]) < pos[1] - pos[3]) {
        if (q[0] < 0) {
            res = q[5];

            if (mode != 0 && Collision_MemoIsNew_800723E0(0, 0) == 0) {
                return res;
            }

            *hit = 1;

            if (mode != 0) {
                Collision_MemoAdd_80072394(0, 0);
            }
        }
    }

    return res;
}
