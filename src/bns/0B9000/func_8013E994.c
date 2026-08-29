#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Node {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Node;

typedef struct Entity {
    char pad00[0x5C];
    u16 unk5C;
    char pad5E[0x02];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x19];
    u8 unk7F;
    char pad80[0x08];
    Anim *unk88;
    char pad8C[0x30];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    char padC8[0x18];
    u32 unkE0;
} Entity;

extern Node D_8013FC50[];

extern void func_80030200(Vec3s *, Vec3s *);
extern void func_8013DC60(s16 *, Vec3s *, Entity *, s32);

void func_8013E994(Entity *e) {
    Vec3s sp10;
    Node *p;
    s32 dx;
    s32 dy;

    if (e->unk5C == e->unk88[e->unk7F].unk0 + 0xD) {
        if (!((e->unkE0 >> 2) & 1)) {
            dx = (e->unk64 * 55) >> 11;
            e->unkBC = D_8013FC50[0].x + dx;
            e->unkBE = D_8013FC50[0].y;
            dy = -((e->unk60 * 55) >> 11);
            e->unkC0 = D_8013FC50[0].z + dy;
            p = &D_8013FC50[1];
            e->unkC2 = p->x - dx;
            e->unkC4 = p->y;
            e->unkC6 = p->z - dy;

            sp10.x = e->unk60;
            sp10.y = 0x578;
            sp10.z = e->unk64;
            func_80030200(&sp10, &sp10);
            sp10.x = sp10.x / 16;
            sp10.y = sp10.y / 16;
            sp10.z = sp10.z / 16;
            func_8013DC60(&e->unkBC, &sp10, e, 0x8F);
            func_8013DC60(&e->unkC2, &sp10, e, 0x8F);
        }
    }
}
