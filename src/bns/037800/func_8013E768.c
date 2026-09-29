#include "ctx.h"

typedef struct SubB {
    u8 unk0[8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
} SubB;

typedef struct EntityA {
    u8 unk0[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[7];
    SubB *unk88;
} EntityA;

extern s32 D_80143160;
extern void Obj_PlaySE_80055424(EntityA *, s32);

s32 func_8013E768(EntityA *arg0) {
    s32 ret;

    ret = 0;
    switch (D_80143160) {
    case 1:
        arg0->unk80 = 5;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
        Obj_PlaySE_80055424(arg0, 0xB6);
        ret = 1;
        break;
    case 2:
        arg0->unk80 = 5;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        Obj_PlaySE_80055424(arg0, 0xB6);
        ret = 1;
        break;
    }
    return ret;
}
