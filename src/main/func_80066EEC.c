#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} UnkStruct80066EEC;

typedef struct {
    char pad0[0xC0];
    u16 unkC0;
    s16 unkC2;
    u16 unkC4;
    u16 unkC6;
    s16 unkC8;
    u16 unkCA;
    char pad1[0xE0 - 0xCC];
    s32 unkE0;
} UnkStructEC2A0;

extern UnkStructEC2A0 D_800EC2A0_player;

void func_80066EEC(UnkStruct80066EEC *arg0, UnkStruct80066EEC *arg1) {
    u16 tmp;

    D_800EC2A0_player.unkC0 = arg0->unk0;
    D_800EC2A0_player.unkC2 = (s16) (arg0->unk2 + 0x100);
    D_800EC2A0_player.unkC4 = arg0->unk4;
    D_800EC2A0_player.unkC6 = arg1->unk0;
    D_800EC2A0_player.unkC8 = (s16) (arg1->unk2 + 0x100);
    tmp = arg1->unk4;
    D_800EC2A0_player.unkE0 |= 4;
    D_800EC2A0_player.unkCA = tmp;
}
