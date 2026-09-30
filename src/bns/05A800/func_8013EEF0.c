#include "ctx.h"
#include "player.h"

typedef struct Sub88 {
    char pad0[0xC];
    u16 unkC;
} Sub88;

typedef struct Entity {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Sub88 *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0xE0 - 0x90];
    u32 unkE0;
} Entity;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern Player D_800EC2A0_player;
extern u8 D_800B1D08[];

extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern void func_8006EDD8(Vec3u *, s32, s32, s32);
extern void func_800702E4(Vec3u *, u8 *, s32, s32, s32);

void func_8013EEF0(Entity *arg0) {
    Vec3u sp18;
    u16 temp;

    arg0->unk80 = 2;
    arg0->unk7F = 3;
    temp = arg0->unk88->unkC;
    arg0->unk82 = 0;
    arg0->unkE0 &= 0xFFEFFFFF;
    arg0->unkE0 &= ~0x1000;
    arg0->unk8F = 0;
    arg0->unk5C = temp;
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0x1000);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    func_8006EDD8(&sp18, 0, 0x1B0, 0xC);
    sp18.y -= 0x80;
    func_800702E4(&sp18, D_800B1D08, 1, 0xC, 0);
}
