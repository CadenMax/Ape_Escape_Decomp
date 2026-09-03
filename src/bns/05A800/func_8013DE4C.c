#include "ctx.h"

typedef struct Sub8013DE4C {
    u8 unk00[0x1C];
    u16 unk1C;
} Sub8013DE4C;

typedef struct Obj8013DE4C {
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x8];
    s16 unk5C;
    u8 unk5E[0x21];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x7];
    Sub8013DE4C *unk88;
} Obj8013DE4C;

void func_8013DE4C(Obj8013DE4C *arg0) {
    if ((arg0->unk50 >> 0x1C) == 6) {
        arg0->unk80 = 3;
        arg0->unk7F = 7;
        arg0->unk5C = arg0->unk88->unk1C;
    }
}
