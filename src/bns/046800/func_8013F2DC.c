#include "ctx.h"
#include "player.h"

typedef struct SubA {
    char pad0[0x4];
    u16 unk4;
} SubA;

typedef struct Entity {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x6];
    u16 unk2C;
    char pad2E[0x2E];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    char pad81[0x7];
    SubA *unk88;
    char pad8C[0x8];
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Entity;

extern Player D_800EC2A0_player;

extern void func_8013F220(Entity *);
extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s16, s32);

void func_8013F2DC(Entity *arg0) {
    u16 temp;

    arg0->unk80 = 3;
    arg0->unk7F = 1;
    temp = arg0->unk88->unk4;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    arg0->unk5C = temp;
    func_8013F220(arg0);
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->unk24), (s16)(D_800EC2A0_player.posZ - arg0->unk2C), 0, 0x1000);
}
