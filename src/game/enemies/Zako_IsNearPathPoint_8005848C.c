#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    s16 pad6;
} Pos8;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

s32 Zako_IsNearPathPoint_8005848C(Zako *z, Vec32 *pos, s32 radius, u8 point) {
    Pos8 *p = &((Pos8 *)z->path)[point];
    s32 dx = p->x - pos->x;
    s32 dz = p->z - pos->z;
    return (dx * dx + dz * dz) < (radius * radius);
}
