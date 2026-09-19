#include "ctx.h"

typedef struct {
    u8 pad[0x28];
    s32 y;
    u8 pad2C[0x68];
    s16 vx, vy, vz;
    u8 pad9A[0x46];
    u32 flags;
} Actor;

s32 func_800526A8(Actor *obj, s16 ground) {
    s16 step = obj->vy;

    if (step < 64)
        step = 64;
    if (obj->y > ground + step && !((obj->flags >> 5) & 1)) {
        obj->vx *= -1;
        obj->vz *= -1;
        obj->flags |= 0x20;
    } else if (obj->y >= ground) {
        obj->y = ground;
        if ((obj->flags >> 10) & 1)
            return 1;
        obj->vy = -obj->vy / 2;
        obj->vx >>= 1;
        obj->vz >>= 1;
        obj->flags |= 0x400;
    }
    return 0;
}
