#include "ctx.h"
#include "player.h"

typedef struct EntitySub {
    u8 pad0[4];
    u16 unk4;
} EntitySub;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
    u8 pad2E[0x2E];
    s16 unk5C;
    u8 pad5E[0x21];
    s8 unk7F;
    s8 unk80;
    u8 pad81[7];
    EntitySub *unk88;
} Entity;

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern void func_800573C0(Entity *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DF40(Entity *arg0) {
    arg0->unk80 = 6;
    arg0->unk7F = 1;
    arg0->unk5C = arg0->unk88->unk4;
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->unk24), (s16)(D_800EC2A0_player.posZ - arg0->unk2C), 0, 0x1000);
    func_800573C0(arg0, 0, 0, 0);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(arg0, 0xB6);
}
