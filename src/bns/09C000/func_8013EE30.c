#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Anim;

typedef struct Actor {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x88 - 0x82];
    Anim *unk88;
    u8 pad8C[0x8F - 0x8C];
    u8 unk8F;
    u8 pad90[0xE0 - 0x90];
    u32 unkE0;
} Actor;

extern Player D_800EC2A0_player;

void func_8013EE30(Actor *arg0, Actor *arg1) {
    Player *pl = &D_800EC2A0_player;
    s32 dx, dz, d, near;

    dx = pl->posX - arg0->unk24;
    dz = pl->posZ - arg0->unk2C;
    d = dx * dx + dz * dz;
    if (d > 0x240000 || arg1->unk81 == 0) {
        arg0->unk80 = 5;
        arg0->unk8F = 0;
        return;
    }
    near = 0x40000;
    if (arg0->unk80 != 6 && d < near) {
        arg0->unk80 = 6;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
        arg0->unkE0 &= ~1;
        arg0->unkE0 &= ~0x10000;
    }
}

