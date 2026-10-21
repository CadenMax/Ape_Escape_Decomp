#include "ctx.h"

typedef struct StructA {
    s16 x;                              // 0x00 centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 centre z
    s16 sizeX;                          // 0x06 half-width
    s16 unk8;
    s16 sizeZ;                          // 0x0A half-depth
} StructA;

typedef struct StructC {
    s32 unk0;
    u8 subShape;                        // 0x04 low byte of the shape word
    u8 pad5[3];
    s32 height;                         // 0x08 mover height
} StructC;

extern s32 *D_800B2194_collisionPos;
extern void Ground_LyingTubeHeight_800500F8(s16 arg0, s16 *arg1, s32 *arg2, s32 *arg3);
extern s32 SquareRoot0(s32 arg0);
extern s32 Collision_ShapeLyingCylinder_80075690(s16 *arg0, StructC *arg1, s32 *arg2);
extern int abs(int);

// Cylinder sub-shapes 0x53/0x54 (from Collision_ShapeCylinder): with the mover inside the bore it pushes ACROSS the axis (0x53: axis x, z kept within cyl.z +- r; 0x54: axis z, x within cyl.x +- r; r = sqrt((radius - 0x100)^2 - height^2) - 0x40), otherwise falls back to Collision_ShapeLyingCylinder with the radius enlarged by 0x100.
s32 Collision_ShapeLyingTube_80075AA0(StructA *cyl, StructC *shape, s32 *push) {
    s32 *d = (s32 *)0x1F800124;
    s32 *r0 = (s32 *)0x1F800130;
    s32 *r1 = (s32 *)0x1F800138;
    s16 buf[6];
    s32 type;
    s32 a;
    s32 b;
    s32 r;
    s32 t;
    s16 i;

    type = shape->subShape;
    d[0] = D_800B2194_collisionPos[0] - cyl->x;
    d[1] = D_800B2194_collisionPos[1] - shape->height - cyl->y;
    d[2] = D_800B2194_collisionPos[2] - cyl->z;
    Ground_LyingTubeHeight_800500F8(type, &cyl->sizeX, d, r1);
    d[0] = D_800B2194_collisionPos[0] - cyl->x;
    d[1] = D_800B2194_collisionPos[1] - cyl->y;
    d[2] = D_800B2194_collisionPos[2] - cyl->z;
    Ground_LyingTubeHeight_800500F8(type, &cyl->sizeX, d, r0);

    if (type == 0x53) {
        d[0] = D_800B2194_collisionPos[0] - cyl->x;
        d[1] = D_800B2194_collisionPos[1] - shape->height - cyl->y;
        d[2] = D_800B2194_collisionPos[2] - cyl->z;
        a = SquareRoot0(d[1] * d[1] + d[2] * d[2]);
        d[0] = D_800B2194_collisionPos[0] - cyl->x;
        d[1] = D_800B2194_collisionPos[1] - cyl->y;
        d[2] = D_800B2194_collisionPos[2] - cyl->z;
        b = SquareRoot0(d[1] * d[1] + d[2] * d[2]);
        if (cyl->sizeZ - 0xC0 < a || cyl->sizeZ - 0xC0 < b) {
            goto copy;
        }

        r = SquareRoot0((cyl->sizeZ - 0x100) * (cyl->sizeZ - 0x100) - shape->height * shape->height) - 0x40;
        if (*r0 == *r1 && cyl->z - r < D_800B2194_collisionPos[2] && D_800B2194_collisionPos[2] < cyl->z + r) {
            return 0;
        }

        if (D_800B2194_collisionPos[2] < cyl->z - r) {
            push[2] = (cyl->z - r) - D_800B2194_collisionPos[2];
        } else if (cyl->z + r < D_800B2194_collisionPos[2]) {
            push[2] = (cyl->z + r) - D_800B2194_collisionPos[2];
        }
    } else if (type == 0x54) {
        d[0] = D_800B2194_collisionPos[0] - cyl->x;
        d[1] = D_800B2194_collisionPos[1] - shape->height - cyl->y;
        d[2] = D_800B2194_collisionPos[2] - cyl->z;
        a = SquareRoot0(d[1] * d[1] + d[0] * d[0]);
        d[0] = D_800B2194_collisionPos[0] - cyl->x;
        d[1] = D_800B2194_collisionPos[1] - cyl->y;
        d[2] = D_800B2194_collisionPos[2] - cyl->z;
        b = SquareRoot0(d[1] * d[1] + d[0] * d[0]);
        if (cyl->sizeX - 0xC0 < a || cyl->sizeX - 0xC0 < b) {
            goto copy;
        }

        r = SquareRoot0((cyl->sizeX - 0x100) * (cyl->sizeX - 0x100) - shape->height * shape->height) - 0x40;
        if (*r0 == *r1 && cyl->x - r < D_800B2194_collisionPos[0] && D_800B2194_collisionPos[0] < cyl->x + r) {
            return 0;
        }

        if (D_800B2194_collisionPos[0] < cyl->x - r) {
            push[0] = (cyl->x - r) - D_800B2194_collisionPos[0];
        } else if (cyl->x + r < D_800B2194_collisionPos[0]) {
            push[0] = (cyl->x + r) - D_800B2194_collisionPos[0];
        }
    } else {
        goto copy;
    }

    if (*r0 < 0) {
        if (*r1 > 0) {
            // do/while(0): its loop weighting tips the register allocation (shape/push/r0 get s8/s7/s4); needed for the byte match
            do {
            push[3] = cyl->y + *r0 - (D_800B2194_collisionPos[1] - shape->height);
            push[4] = *r0;
            push[5] = abs(*r0);
            } while (0);
        }
    }

    return 1;
copy:
    for (i = 0; i < 6; i++) {
        buf[i] = ((s16 *)cyl)[i];
    }

    if (type == 0x53) {
        buf[5] += 0x100;
    } else if (type == 0x54) {
        buf[3] += 0x100;
    }

    return Collision_ShapeLyingCylinder_80075690(buf, shape, push);
}
