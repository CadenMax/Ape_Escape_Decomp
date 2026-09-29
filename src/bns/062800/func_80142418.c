#include "ctx.h"

typedef struct SubB {
    u8 unk00[4];
    u16 unk04;
} SubB;

typedef struct EntityA {
    u8 unk00[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[7];
    SubB *unk88;
    u8 unk8C[3];
    s8 unk8F;
} EntityA;

extern s32 func_801423E4(EntityA *);
extern void Obj_PlaySE_80055424(EntityA *, s32);

void func_80142418(EntityA *arg0) {
    if (func_801423E4(arg0) != 0) {
        arg0->unk80 = 2;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk04;
        Obj_PlaySE_80055424(arg0, 0x62);
        arg0->unk8F = 0;
    }
}
