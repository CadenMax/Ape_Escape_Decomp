#include "ctx.h"

typedef struct SubStruct {
    u8 unk0[0x8];
    u16 unk8;
} SubStruct;

typedef struct Entity {
    u8 unk0[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x88 - 0x81];
    SubStruct *unk88;
    u8 unk8C[0xE0 - 0x8C];
    s32 unkE0;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_801406A8(Entity *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
    arg0->unkE0 &= ~1;
}
