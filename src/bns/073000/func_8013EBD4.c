#include "ctx.h"

typedef struct Sub8013EBD4 {
    char pad0[0xC];
    u16 unkC;
} Sub8013EBD4;

typedef struct Obj8013EBD4 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Sub8013EBD4 *unk88;
    char pad8C[0xE0 - 0x8C];
    u32 unkE0;
} Obj8013EBD4;

extern s32 func_80056030(Obj8013EBD4 *, s32, s32, s32);
extern void func_80055C20(Obj8013EBD4 *, s16);
extern void func_8013EA38(Obj8013EBD4 *);
extern s32 func_8005656C(Obj8013EBD4 *, s32, s32, s32, s32);
extern void func_8013E980(Obj8013EBD4 *);

void func_8013EBD4(Obj8013EBD4 *arg0) {
    if (arg0->unk7F == 2) {
        func_80055C20(arg0, (s16) func_80056030(arg0, 0x3C, 0, 0));
        func_8013EA38(arg0);
    }
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0x200) == 0) {
        arg0->unk80 = 3;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC + 0x23;
    }
    if (!(arg0->unkE0 & 1)) {
        func_8013E980(arg0);
    }
}
