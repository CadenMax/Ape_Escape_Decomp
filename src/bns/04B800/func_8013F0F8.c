#include "ctx.h"

typedef struct Vec3s {
    u16 x;
    u16 y;
    u16 z;
} Vec3s;

typedef struct Entity {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x44 - 0x2E];
    u16 unk44;
    u8 pad46[0x60 - 0x46];
    Vec3s unk60;
    u8 pad66[0x94 - 0x66];
    Vec3s unk94;
    u8 pad9A[0xA8 - 0x9A];
    u16 unkA8;
    u8 padAA[0xB4 - 0xAA];
    s32 unkB4;
    u8 padB8[0xBC - 0xB8];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    u8 padC2[0xE0 - 0xC2];
    u16 unkE0;
    u16 unkE2;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_80055738(Entity *, s32, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void func_8013EF6C(Entity *);

void func_8013F0F8(Entity *e) {
    Vec3s *p;

    if (func_8005830C(e, 0) == 6) {
        Obj_PlaySE_80055424(e, 0x5F);
        func_8013EF6C(e);
        return;
    }
    if (e->unkE2 & 1) {
        func_80056DE4(e, 0x53, 0x37, 0);
    }
    if (func_80055738(e, e->unkBC, e->unkBE, e->unkC0, (s32)(s16)e->unkA8 >> 3) != 0) {
        func_8013EF6C(e);
        return;
    }
    p = &e->unk60;
    p->x = e->unk94.x;
    p->y = e->unk94.y;
    p->z = e->unk94.z;
    *(u32 *)&e->unkE0 = (*(u32 *)&e->unkE0 & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(e);
    e->unkB4 = func_80058240(e, (s16)(e->unk44 + 0x32), e->unk24, (s16)(e->unk28 - 0x1E), e->unk2C, 1, 0x103);
}
