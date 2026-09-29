#include "ctx.h"

typedef struct SubB {
    u8 unk0[0x8];
    u16 unk8;
} SubB;

typedef struct EntityA {
    u8 unk0[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x7];
    SubB *unk88;
} EntityA;

extern void Obj_PlaySE_80055424(EntityA *, s32);

void func_8013D7D4(EntityA *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_PlaySE_80055424(arg0, 0xAE);
}
