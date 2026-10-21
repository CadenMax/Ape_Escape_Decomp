#include "ctx.h"

// Height overlap for the Collision_Shape* handlers: (mover y, mover height, shape y, shape height); true when sample heights of one span fall inside the other
s32 Collision_OverlapsHeight_800504B0(s32 y, s32 height, s32 shapeY, s32 shapeHeight) {
    if (y - 0x60 > shapeY - shapeHeight && y - 0x60 < shapeY) {
        return 1;
    }

    if (height < 0x60) {
        return 0;
    }

    if (y - height / 2 > shapeY - shapeHeight && y - height / 2 < shapeY) {
        return 1;
    }

    if (y - height > shapeY - shapeHeight && y - height < shapeY) {
        return 1;
    }

    if (y - 0x60 > shapeY - shapeHeight && y - height < shapeY - shapeHeight) {
        return 1;
    }

    if (y - 0x60 > shapeY - shapeHeight / 2 && y - height < shapeY - shapeHeight / 2) {
        return 1;
    }

    if (y - 0x60 > shapeY && y - height < shapeY) {
        return 1;
    }

    return 0;
}
