#include "ctx.h"

typedef struct Entity {
    char pad0[0x80];
    s8 unk80;
    char pad81[0xE];
    s8 unk8F;
    char pad90[0x18];
    s16 unkA8;
    char padAA[0x12];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    char padC2[0x1E];
    s32 unkE0;
} Entity;

typedef struct Unk800EC2A0 {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;

void func_80140284(Entity *arg0) {
    arg0->unk80 = 3;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x10000;
    arg0->unkBC = D_800EC2A0_player.unk24;
    arg0->unkC0 = D_800EC2A0_player.unk2C;
    arg0->unkBE = D_800EC2A0_player.unk28 - 0xC8;
    arg0->unk8F = 0;
}
