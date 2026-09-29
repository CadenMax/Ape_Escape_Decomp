#include "ctx.h"

typedef struct Sub {
    char pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Sub;

typedef struct Ent {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Sub *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0xC8 - 0x90];
    u8 unkC8;
    char padC9[0xDD - 0xC9];
    u8 unkDD;
} Ent;

extern void func_8013E2A4(Ent *, s32);
extern void func_8013E980(Ent *);
extern void Obj_PlaySE_80055424(Ent *, s32);

void func_8013EE4C(Ent *arg0) {
    switch (arg0->unk7F) {
    case 9:
        arg0->unk7F = 8;
        arg0->unk5C = arg0->unk88->unk20;
        arg0->unkC8 = 0xC;
        arg0->unkDD = 1;
        arg0->unk8F = 0;
        func_8013E2A4(arg0, 1);
        Obj_PlaySE_80055424(arg0, 0x14);
        break;
    case 8:
        arg0->unk8F++;
        if (arg0->unk8F == 1) {
            arg0->unk7F = 7;
            arg0->unk5C = arg0->unk88->unk1C;
        }
        break;
    case 7:
        func_8013E980(arg0);
        break;
    }
}
