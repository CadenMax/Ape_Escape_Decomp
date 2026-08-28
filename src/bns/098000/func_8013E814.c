#include "ctx.h"

typedef struct Sub8013E814 {
    char pad0[0x14];
    u16 unk14;
} Sub8013E814;

typedef struct Obj8013E814 {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Sub8013E814 *unk88;
} Obj8013E814;

extern s32 D_80140D40;

void func_8013E814(Obj8013E814 *arg0) {
    Sub8013E814 *sub = arg0->unk88;
    arg0->unk80 = 3;
    arg0->unk7F = 5;
    D_80140D40 = 0;
    arg0->unk5C = sub->unk14;
}
