#include "ctx.h"

typedef struct {
    s32 unk00[9];
    VECTOR pos;
} Thing;

extern VECTOR D_80140D00;
extern SVECTOR D_80140D38;

void func_8013EC24(Thing *arg0) {
    s32 z;
    D_80140D00.vx = arg0->pos.vx;
    D_80140D00.vy = arg0->pos.vy - 0x1A4;
    z = arg0->pos.vz;
    D_80140D38.vx = D_80140D00.vx;
    D_80140D00.vz = z;
    D_80140D38.vy = D_80140D00.vy - 0xB4;
    D_80140D38.vz = D_80140D00.vz;
}
