#include "ctx.h"
#include "player.h"

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x80];
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 pad81[0xE];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ u8 pad90[0x18];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ u8 padAA[0x12];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ u8 padC2[0x1E];
    /* 0xE0 */ s32 unkE0;
} Entity;

extern Player D_800EC2A0_player;

void func_8013F21C(Entity *arg0) {
    arg0->unk80 = 3;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x10000;
    arg0->unkBC = D_800EC2A0_player.posX;
    arg0->unkC0 = D_800EC2A0_player.posZ;
    arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
    arg0->unk8F = 0;
}
