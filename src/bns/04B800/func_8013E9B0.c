#include "ctx.h"

typedef struct Sub8013E9B0 {
    char pad0[0x14];
    u16 unk14;
} Sub8013E9B0;

typedef struct Obj8013E9B0 {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x8];
    s16 unk5C;
    char pad5E[0x21];
    s8 unk7F;
    u8 unk80;
    char pad81[0x7];
    Sub8013E9B0 *unk88;
    char pad8C[0x42];
    s8 unkCE;
} Obj8013E9B0;

extern void func_80052600(Obj8013E9B0 *);
extern void func_80052884(Obj8013E9B0 *);

void func_8013E9B0(Obj8013E9B0 *arg0) {
    if ((arg0->unk80 != 1) && ((arg0->unk50 >> 0x1C) == 0xB)) {
        arg0->unkCE = 3;
        arg0->unk7F = 5;
        arg0->unk5C = arg0->unk88->unk14;
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
