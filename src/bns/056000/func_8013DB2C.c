#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u32 unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    u16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
    u16 unkA8;
    s16 unkAA;
    char padAC[0xE0 - 0xAC];
    u32 unkE0;
} Entity;

extern void func_80056DE4(Entity *, s32, s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_800A3820(SVECTOR *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DB2C(Entity *p) {
    SVECTOR sp10;
    SVECTOR sp18;
    s32 x;
    s32 y;
    s32 limit;
    s32 dz;
    s32 dx;
    s32 vz;
    s32 vx;

    func_80056DE4(p, 0, 0, -1);
    vx = (func_8002FC40(p->unkAA) * ((s16)p->unkA8 >> 3)) >> 12;
    vz = (func_8002FB70(p->unkAA) * ((s16)p->unkA8 >> 3)) >> 12;
    x = p->unk24 + vx;
    dx = x - p->unk9A;
    dz = (p->unk2C + vz) - p->unk9E;
    if (((dx * dx) + (dz * dz)) < (p->unkA6 * p->unkA6)) {
        p->unk24 = x;
        p->unk2C = p->unk2C + vz;
        func_800A3820(&sp18, 0, 8);
        sp18.vx = p->unk24;
        sp18.vy = p->unk28;
        sp18.vz = p->unk2C;
        sp10 = sp18;
        Effect_Spawn_80069918(9, &sp10);
    }
    limit = p->unk9C;
    y = p->unk28 + ((s16)p->unk96 >> 3);
    p->unk28 = y;
    p->unk96 = p->unk96 + 0xE;
    if (limit < y) {
        p->unkA8 = 0x140;
        p->unk28 = limit;
        p->unk98 = 0;
        p->unk96 = 0;
        p->unk94 = 0;
        p->unk80 = 7;
        p->unkE0 = p->unkE0 & 0xFFFEFFFF;
        Obj_PlaySE_80055424(p, 0x2B);
        if (p->unk7F != 7) {
            p->unk7F = 7;
            p->unk5C = *(u16 *)(p->unk88 + p->unk7F * 4);
        }
    }
}
