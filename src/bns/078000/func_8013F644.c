#include "ctx.h"
#include "player.h"

typedef struct Sub88 {
    u8 pad0[0xC];
    u16 unkC;
} Sub88;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    s8 unk82;
    u8 pad83[0x88 - 0x83];
    Sub88 *unk88;
    u8 pad8C[0x8F - 0x8C];
    s8 unk8F;
    u8 pad90[0xE0 - 0x90];
    s32 unkE0;
} Entity;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Player D_800EC2A0_player;
extern u8 D_800B1D08;

extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern void func_8006EDD8(Vec3s *, s32, s32, s32);
extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);

void func_8013F644(Entity *arg0) {
    Vec3s sp18;

    arg0->unk80 = 2;
    arg0->unk7F = 3;
    arg0->unk5C = arg0->unk88->unkC;
    arg0->unk82 = 0;
    arg0->unkE0 &= 0xFFEFFFFF;
    arg0->unkE0 &= ~0x1000;
    arg0->unk8F = 0;
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->unk24), (s16)(D_800EC2A0_player.posZ - arg0->unk2C), 0, 0x1000);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    func_8006EDD8(&sp18, 0, 0x1B0, 0xC);
    sp18.y -= 0x80;
    func_800702E4(&sp18, &D_800B1D08, 1, 0xC, 0);
}
