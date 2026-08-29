#include "ctx.h"

typedef struct SubA {
    u8 unk0[4];
    u16 unk4;
} SubA;

typedef struct ObjA {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    SubA *unk88;
} ObjA;

void func_8013D6CC(ObjA *arg0) {
    arg0->unk80 = 4;
    arg0->unk7F = 1;
    arg0->unk5C = arg0->unk88->unk4;
}
