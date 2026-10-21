#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 sx;
    s16 sy;
    s16 sz;
    u16 flags;
    s16 pad;
} Unk8004628C;

typedef struct {
    s32 count;
    Unk8004628C *items;
} Unk800B4DF0;

extern Unk800B4DF0 D_800B4DF0_areaBoxes;

s32 Room_AreaMaskAt_8004628C(s32 x, s32 y, s32 z, s32 arg3) {
    s32 i;
    s32 result;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 count;
    Unk8004628C *p;

    result = 0;
    count = D_800B4DF0_areaBoxes.count;
    p = D_800B4DF0_areaBoxes.items;

    for (i = 0; i < count; i++) {
        dx = p->x - x;
        dy = p->y - y;
        dz = p->z - z;

        if (dx < 0) {
            dx = -dx;
        }

        if (dy < 0) {
            // dy takes -dx here (in the original code, byte-identical)
            dy = -dx;
        }

        if (dz < 0) {
            dz = -dz;
        }

        if (dx < p->sx && dy < p->sy && dz < p->sz) {
            result |= p->flags;
        }

        p++;
    }

    if (result == 0) {
        result = 0xFFFF;

        if (arg3 == 0) {
            result = 0x8000;
        }
    }

    return result;
}
