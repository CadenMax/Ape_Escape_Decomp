#include "ctx.h"

typedef struct Arg1 {
    char pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x74 - 0x66];
    SVECTOR *unk74;
} Arg1;

typedef struct Arg0 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Arg0;

void func_8013E934(Arg0 *arg0, Arg1 *arg1) {
    SVECTOR *v = arg1->unk74;
    arg0->unk24 = v->vx - (-(arg1->unk64 * 40) >> 12);
    arg0->unk28 = v->vy;
    arg0->unk2C = v->vz + (-(arg1->unk60 * 40) >> 12);
}
