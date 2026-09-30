#include "ctx.h"
#include "player.h"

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

extern Player D_800EC2A0_player;

void func_80140284(Entity *arg0) {
    arg0->unk80 = 3;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x10000;
    arg0->unkBC = D_800EC2A0_player.posX;
    arg0->unkC0 = D_800EC2A0_player.posZ;
    arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
    arg0->unk8F = 0;
}
