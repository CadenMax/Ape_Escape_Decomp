#include "ctx.h"
#include "player.h"

typedef struct SubA {
    u8 unk00[0x4];
    u16 unk04;
} SubA;

typedef struct EntityA {
    u8 unk00[0x24];
    s16 unk24;
    u8 unk26[0x2C - 0x26];
    s16 unk2C;
    u8 unk2E[0x5C - 0x2E];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x88 - 0x81];
    SubA *unk88;
    u8 unk8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} EntityA;

extern Player D_800EC2A0_player;

extern void func_8013E528(EntityA *);
extern void Obj_TurnToward_8005687C(EntityA *, s16, s16, s32, s32);

void func_8013E5E4(EntityA *arg0) {
    u16 temp;

    arg0->unk80 = 3;
    arg0->unk7F = 1;
    temp = arg0->unk88->unk04;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    arg0->unk5C = temp;
    func_8013E528(arg0);
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0x1000);
}
