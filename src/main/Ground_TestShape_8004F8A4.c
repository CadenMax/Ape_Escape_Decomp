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

s32 Ground_TestShape_8004F8A4(s32 arg0, Struct8004F8A4 *arg1, Vec3_8004F8A4 *arg2, Vec2_8004F8A4 *arg3) {
    Work8004F8A4 work;
    s32 ret;

    work.pos[0] = arg2->x - arg1->unk0;
    work.pos[1] = arg2->y;
    work.pos[2] = arg2->z - arg1->unk4;
    work.rot[0] = arg1->unk6;
    work.rot[1] = arg1->unk8;
    work.rot[2] = arg1->unkA;
    work.out[0] = arg1->unk2;
    ret = ((s32 (*)(s16, u16 *, s32 *, s32 *)) D_800AF260_groundShapes[arg0])(arg0, work.rot, work.pos, work.out);
    if ((u32) (arg0 - 0x40) < 4U) {
        arg3->unk0 = arg1->unk2 - work.out[1];
        arg3->unk4 = work.out[0] - work.out[1];
    } else {
        arg3->unk0 = arg1->unk2;
        arg3->unk4 = work.out[0];
    }
    return ret;
}
