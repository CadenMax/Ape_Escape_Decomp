#include "ctx.h"

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    s16 pad6;
} Pos8;

typedef struct {
    char pad[0x90];
    Pos8 *positions;
} Struct90;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

s32 func_8005848C(Struct90 *arg0, Vec32 *arg1, s32 arg2, u8 arg3) {
    Pos8 *p = &arg0->positions[arg3];
    s32 dx = p->x - arg1->x;
    s32 dz = p->z - arg1->z;
    return (dx * dx + dz * dz) < (arg2 * arg2);
}
