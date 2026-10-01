#include "ctx.h"

typedef struct Struct80072D88 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct80072D88;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Collision_ClampFallToGround_80072D88(Struct80072D88 *shape) {
    s32 dy;

    if (shape->unk10 < 0x20) {
        return 0;
    }
    dy = 0x20;
loop:
    if ((shape->unk10 - dy) < 0) {
        return 0;
    }
    if (Ground_GetHeight_80043420(shape->unk0 + shape->unkC, shape->unk4 + dy, shape->unk8 + shape->unk14) < (shape->unk4 + dy)) {
        shape->unk10 = dy;
        return 0;
    }
    dy += 0x20;
    goto loop;
}
