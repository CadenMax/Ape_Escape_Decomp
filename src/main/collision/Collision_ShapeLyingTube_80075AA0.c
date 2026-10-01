#include "ctx.h"

typedef struct StructA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} StructA;

typedef struct StructC {
    s32 unk0;
    u8 unk4;
    u8 pad5[3];
    s32 unk8;
} StructC;

extern s32 *D_800B2194_collisionPos;
extern void Ground_LyingTubeHeight_800500F8(s16 arg0, s16 *arg1, s32 *arg2, s32 *arg3);
extern s32 func_800303E0(s32 arg0);
extern s32 Collision_ShapeLyingCylinder_80075690(s16 *arg0, StructC *arg1, s32 *arg2);
extern int abs(int);

// Cylinder sub-shapes 0x53/0x54 (from Collision_ShapeCylinder): inside radius-0x100 it pushes along the axis, otherwise falls back to Collision_ShapeLyingCylinder with the radius enlarged by 0x100.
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

    type = shape->unk4;
    d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
    d[1] = D_800B2194_collisionPos[1] - shape->unk8 - cyl->unk2;
    d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
    Ground_LyingTubeHeight_800500F8(type, &cyl->unk6, d, r1);
    d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
    d[1] = D_800B2194_collisionPos[1] - cyl->unk2;
    d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
    Ground_LyingTubeHeight_800500F8(type, &cyl->unk6, d, r0);
    if (type == 0x53) {
        d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
        d[1] = D_800B2194_collisionPos[1] - shape->unk8 - cyl->unk2;
        d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
        a = func_800303E0(d[1] * d[1] + d[2] * d[2]);
        d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
        d[1] = D_800B2194_collisionPos[1] - cyl->unk2;
        d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
        b = func_800303E0(d[1] * d[1] + d[2] * d[2]);
        if (cyl->unkA - 0xC0 < a || cyl->unkA - 0xC0 < b) {
            goto copy;
        }
        r = func_800303E0((cyl->unkA - 0x100) * (cyl->unkA - 0x100) - shape->unk8 * shape->unk8) - 0x40;
        if (*r0 == *r1 && cyl->unk4 - r < D_800B2194_collisionPos[2] && D_800B2194_collisionPos[2] < cyl->unk4 + r) {
            return 0;
        }
        if (D_800B2194_collisionPos[2] < cyl->unk4 - r) {
            push[2] = (cyl->unk4 - r) - D_800B2194_collisionPos[2];
        } else if (cyl->unk4 + r < D_800B2194_collisionPos[2]) {
            push[2] = (cyl->unk4 + r) - D_800B2194_collisionPos[2];
        }
    } else if (type == 0x54) {
        d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
        d[1] = D_800B2194_collisionPos[1] - shape->unk8 - cyl->unk2;
        d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
        a = func_800303E0(d[1] * d[1] + d[0] * d[0]);
        d[0] = D_800B2194_collisionPos[0] - cyl->unk0;
        d[1] = D_800B2194_collisionPos[1] - cyl->unk2;
        d[2] = D_800B2194_collisionPos[2] - cyl->unk4;
        b = func_800303E0(d[1] * d[1] + d[0] * d[0]);
        if (cyl->unk6 - 0xC0 < a || cyl->unk6 - 0xC0 < b) {
            goto copy;
        }
        r = func_800303E0((cyl->unk6 - 0x100) * (cyl->unk6 - 0x100) - shape->unk8 * shape->unk8) - 0x40;
        if (*r0 == *r1 && cyl->unk0 - r < D_800B2194_collisionPos[0] && D_800B2194_collisionPos[0] < cyl->unk0 + r) {
            return 0;
        }
        if (D_800B2194_collisionPos[0] < cyl->unk0 - r) {
            push[0] = (cyl->unk0 - r) - D_800B2194_collisionPos[0];
        } else if (cyl->unk0 + r < D_800B2194_collisionPos[0]) {
            push[0] = (cyl->unk0 + r) - D_800B2194_collisionPos[0];
        }
    } else {
        goto copy;
    }
    if (*r0 < 0) {
        if (*r1 > 0) {
            do {
            push[3] = cyl->unk2 + *r0 - (D_800B2194_collisionPos[1] - shape->unk8);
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
