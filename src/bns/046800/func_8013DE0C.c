#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Entity;

typedef struct Vec3s {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s;

extern void func_80058240(Entity *, s16, s16, s16, s16, s16, s16);

void func_8013DE0C(Entity *e, s32 arg1, s32 arg2) {
    Vec3s sv;

    sv.vx = e->unk24 + ((e->unk60 * arg1) >> 12);
    sv.vy = e->unk28;
    sv.vz = e->unk2C + ((e->unk64 * arg1) >> 12);
    func_80058240(e, arg2, sv.vx, sv.vy, sv.vz, e->unk48, e->unk4A);
}
