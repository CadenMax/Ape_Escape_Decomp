#include "ctx.h"

typedef struct Entry88 {
    u16 unk0;
    u16 unk2;
} Entry88;

typedef struct Obj8013E554 {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    Entry88 *unk88;
    u8 pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    u8 padCF[0xE0 - 0xCF];
    u32 unkE0;
} Obj8013E554;

extern void func_800573C0(Obj8013E554 *, int, int, int);
extern void func_80052600(Obj8013E554 *);
extern void func_80052884(Obj8013E554 *);

void func_8013E554(Obj8013E554 *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        if (((arg0->unkE0 >> 1) & 1) == 0) {
            arg0->unkCE = arg0->unk7F;
            arg0->unk7F = arg0->unkCD;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            func_800573C0(arg0, 0, 0, 0);
            func_80052600(arg0);
            func_80052884(arg0);
        }
    }
}
