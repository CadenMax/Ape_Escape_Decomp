#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct Struct800EC2A0 {
    u8 unk0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;
extern u8 D_800B1F54[];

extern void func_800A3820(void *a0, s32 a1, s32 a2);
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_8006C5EC(void) {
    Vec8 sp18;
    Vec8 sp20;
    Vec8 sp28;
    s32 i;

    func_800A3820(&sp20, 0, 8);
    sp20.vx = D_800EC2A0_player.unk24;
    sp20.vy = D_800EC2A0_player.unk28 - 0x50;
    sp20.vz = D_800EC2A0_player.unk2C;
    sp18 = sp20;
    func_800A3820(&sp28, 0, 8);
    sp28.vx = D_800EC2A0_player.unk30;
    sp28.vy = D_800EC2A0_player.unk34;
    sp28.vz = D_800EC2A0_player.unk38;
    sp20 = sp28;
    func_800702E4(&sp18, D_800B1F54, 1, 0, &sp20);
    i = 0;
    do {
        Effect_Spawn_80069918(4, &sp18);
        Effect_Spawn_80069918(3, &sp18);
        i++;
    } while (i < 2);
}
