#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 radiusX, radiusY, radiusZ;
} Bounds;

s32 Collision_BoxOutOfRange_80073B00(Bounds *box, VECTOR *pos) {
    if ((box->x - pos->vx < 0 ? pos->vx - box->x : box->x - pos->vx) < box->radiusX + 512 &&
        (box->y - pos->vy < 0 ? pos->vy - box->y : box->y - pos->vy) < box->radiusY + 512 &&
        (box->z - pos->vz < 0 ? pos->vz - box->z : box->z - pos->vz) < box->radiusZ + 512) {
        return 0;
    }

    return -1;
}
