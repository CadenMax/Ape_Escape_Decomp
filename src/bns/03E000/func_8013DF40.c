#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x32];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x65];
    s8 unkCB;
} Entity;

extern void func_8013DC78(Vec3s *, Vec3s *, s32);

void func_8013DF40(Entity *e) {
    Vec3s pos;
    Vec3s rot;

    rot.x = e->unk60 / 48;
    rot.y = 0;
    rot.z = e->unk64 / 48;
    pos.x = e->unk24 + ((e->unk60 * 85) >> 11);
    pos.y = e->unk28 - 90;
    pos.z = e->unk2C + ((e->unk64 * 85) >> 11);
    func_8013DC78(&pos, &rot, e->unkCB);
}
