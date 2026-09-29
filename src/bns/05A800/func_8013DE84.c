#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    union {
        s16 h;
        s32 w;
    } unk28;
    s16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    char pad62[2];
    s16 unk64;
    char pad66[0x8F - 0x66];
    u8 unk8F;
    char pad90[0xCB - 0x90];
    s8 unkCB;
} Entity;

extern s32 D_800EC2C8;
extern void func_8013D8F8(s32, Vec3s *, Vec3s *);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DE84(Entity *e) {
    Vec3s a;
    Vec3s b;

    if (e->unk8F < 3) {
        a.x = e->unk24;
        a.y = e->unk28.h - 0x82;
        a.z = e->unk2C;
        b.x = (e->unk60 * 5) >> 8;
        b.y = (D_800EC2C8 - e->unk28.w) / 20;
        b.z = (e->unk64 * 5) >> 8;
        func_8013D8F8(e->unkCB, &a, &b);
        e->unk8F++;
        Obj_PlaySE_80055424(e, 0xB2);
    }
}
