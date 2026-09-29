#include "ctx.h"

typedef struct SubA {
    char pad0[0xC];
    u16 unkC;
} SubA;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    s8 unk82;
    char pad83[0x88 - 0x83];
    SubA *unk88;
    char pad8C[0x8F - 0x8C];
    s8 unk8F;
    char pad90[0xE0 - 0x90];
    u32 unkE0;
} Actor;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

extern struct {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
} D_800EC2A0_player;

extern u8 D_800B1D08[];

extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8006EDD8(Vec3u *, s32, s32, s32);
extern void func_800702E4(Vec3u *, u8 *, s32, s32, s32);

void func_8013ED7C(Actor *arg0) {
    Vec3u sp18;
    u32 temp;

    arg0->unk80 = 2;
    arg0->unk7F = 3;
    arg0->unk5C = arg0->unk88->unkC;
    arg0->unk82 = 0;
    temp = arg0->unkE0 & 0xFFEFFFFF;
    arg0->unkE0 = temp & 0xFFFFEFFF;
    arg0->unk8F = 0;
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.unk24 - arg0->unk24), (s16) (D_800EC2A0_player.unk2C - arg0->unk2C), 0, 0x1000);
    sp18.x = arg0->unk24;
    sp18.y = arg0->unk28;
    sp18.z = arg0->unk2C;
    func_8006EDD8(&sp18, 0, 0x1B0, 0xC);
    sp18.y -= 0x80;
    func_800702E4(&sp18, D_800B1D08, 1, 0xC, 0);
}
