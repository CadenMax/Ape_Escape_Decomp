#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} Struct8004F8A4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8004F8A4;

typedef struct {
    s32 unk0;
    s32 unk4;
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

    work.pos[0] = pos->x - obj->unk0;
    work.pos[1] = pos->y;
    work.pos[2] = pos->z - obj->unk4;
    work.rot[0] = obj->unk6;
    work.rot[1] = obj->unk8;
    work.rot[2] = obj->unkA;
    work.out[0] = obj->unk2;
    ret = ((s32 (*)(s16, u16 *, s32 *, s32 *)) D_800AF260_groundShapes[shape])(shape, work.rot, work.pos, work.out);
    if ((u32) (shape - 0x40) < 4U) {
        out->unk0 = obj->unk2 - work.out[1];
        out->unk4 = work.out[0] - work.out[1];
    } else {
        out->unk0 = obj->unk2;
        out->unk4 = work.out[0];
    }
    return ret;
}
