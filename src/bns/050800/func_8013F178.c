#include "ctx.h"

typedef struct Unk88 {
    u8 pad0[8];
    u16 unk8;
} Unk88;

typedef struct Entity8013F178 {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[7];
    Unk88 *unk88;
} Entity8013F178;

extern void Obj_PlaySE_80055424(Entity8013F178 *, s32);

void func_8013F178(Entity8013F178 *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
}
