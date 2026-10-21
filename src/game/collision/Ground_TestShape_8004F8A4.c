#include "ctx.h"

typedef struct {
    s16 x;                              // 0x00 centre x
    s16 y;                              // 0x02 base y; y grows down, so the box spans y - sizeY (top) .. y (Collision_OverlapsHeight_800504B0, Ground_FindFloor_8004D8E0: floor = y - sizeY)
    s16 z;                              // 0x04 centre z
    u16 sizeX;                          // 0x06 half-width
    u16 sizeY;                          // 0x08 height
    u16 sizeZ;                          // 0x0A half-depth
} Struct8004F8A4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8004F8A4;

typedef struct {
    s32 y;                              // the shape's base y (obj y, minus out[1] for shapes 0x40-0x43)
    s32 height;                         // height of the shape
} Vec2_8004F8A4;

typedef struct {
    s16 unk00[3];
    u16 rot[3];
    s32 unk0C[3];
    s32 out[2];
    s32 pos[3];
} Work8004F8A4;

extern void *D_800AF260_groundShapes[];

s32 Ground_TestShape_8004F8A4(s32 shape, Struct8004F8A4 *obj, Vec3_8004F8A4 *pos, Vec2_8004F8A4 *out) {
    Work8004F8A4 work;
    s32 ret;

    work.pos[0] = pos->x - obj->x;
    work.pos[1] = pos->y;
    work.pos[2] = pos->z - obj->z;
    work.rot[0] = obj->sizeX;
    work.rot[1] = obj->sizeY;
    work.rot[2] = obj->sizeZ;
    work.out[0] = obj->y;
    ret = ((s32 (*)(s16, u16 *, s32 *, s32 *)) D_800AF260_groundShapes[shape])(shape, work.rot, work.pos, work.out);

    if ((u32) (shape - 0x40) < 4U) {
        out->y = obj->y - work.out[1];
        out->height = work.out[0] - work.out[1];
    } else {
        out->y = obj->y;
        out->height = work.out[0];
    }

    return ret;
}
