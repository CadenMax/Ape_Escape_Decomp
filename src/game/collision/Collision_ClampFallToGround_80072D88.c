#include "ctx.h"

typedef struct Struct80072D88 {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
} Struct80072D88;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Collision_ClampFallToGround_80072D88(Struct80072D88 *shape) {
    s32 dy;

    if (shape->moveY < 0x20) {
        return 0;
    }

    for (dy = 0x20; ; dy += 0x20) {
        if ((shape->moveY - dy) < 0) {
            return 0;
        }

        if (Ground_GetHeight_80043420(shape->x + shape->moveX, shape->y + dy, shape->z + shape->moveZ) < (shape->y + dy)) {
            shape->moveY = dy;
            return 0;
        }
    }
}
