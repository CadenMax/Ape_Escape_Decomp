#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x60 - 0x3C];
    SVECTOR unk60;
    u8 pad68[0x12C - 0x68];
    s32 unk12C;
} UnkEC2A0;

typedef struct {
    u8 pad0[0x6C];
    SVECTOR unk6C;
    SVECTOR unk74;
} UnkE6990;

typedef struct {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1E[0x2C - 0x1E];
    s32 unk2C;
    u8 pad30[0x68 - 0x30];
    s32 unk68;
    s32 unk6C;
    s32 unk70;
} Scratch;

extern UnkEC2A0 D_800EC2A0_player;
extern UnkE6990 D_800E6990_cameraCtl;

extern void func_800154FC(UnkEC2A0 *, SVECTOR *);

void func_80047DC4(void) {
    Scratch *sp;

    func_800154FC(&D_800EC2A0_player, (SVECTOR *)0x1F800010);
    *(SVECTOR *)0x1F800040 = D_800EC2A0_player.unk60;
    sp = (Scratch *)0x1F800000;
    sp->x = D_800EC2A0_player.unk24;
    sp->y = D_800EC2A0_player.unk28;
    sp->z = D_800EC2A0_player.unk2C;
    sp->unk68 = D_800EC2A0_player.unk30;
    sp->unk6C = D_800EC2A0_player.unk34;
    sp->unk70 = D_800EC2A0_player.unk38;
    sp->unk2C = D_800EC2A0_player.unk12C;
    D_800E6990_cameraCtl.unk6C = *(SVECTOR *)0x1F800010;
    D_800E6990_cameraCtl.unk74 = *(SVECTOR *)0x1F800040;
}
