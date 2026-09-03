#include "ctx.h"

typedef struct Foo {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x10];
    u16 unk18;
    u8 pad1A[0x1E];
} Foo;

typedef struct Bar {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    u16 unk12;
    u16 unk14;
    u16 unk16;
} Bar;

typedef struct Globals {
    u8 pad0[0x8214];
    Foo *unk8214;
    u8 pad8218[0x10];
    Bar *unk8228;
} Globals;

extern Globals D_800EC410;

s32 func_8014173C(s16 arg0, s16 arg1) {
    Bar *a;
    Foo *b;

    a = &D_800EC410.unk8228[arg0];
    b = &D_800EC410.unk8214[a->unk4];
    b->unk18 = (b->unk18 & 0xFFF0) | 2;
    a->unk2 = arg1;
    a->unk12 = b->unk0;
    a->unk14 = b->unk2;
    a->unk16 = b->unk4;
    return 0;
}
