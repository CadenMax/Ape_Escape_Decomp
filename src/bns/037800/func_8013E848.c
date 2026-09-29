#include "ctx.h"

typedef struct Sub8013E848 {
    u8 unk00[0x24];
    u16 unk24;
} Sub8013E848;

typedef struct Obj8013E848 {
    u8 unk00[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81[0x88 - 0x81];
    Sub8013E848 *unk88;
} Obj8013E848;

extern s32 D_80143160;
extern void func_8013E7EC(Obj8013E848 *);
extern void Obj_Countdown_800558AC(Obj8013E848 *, s32);

void func_8013E848(Obj8013E848 *arg0) {
    if ((u32) (arg0->unk7F - 2) < 2U) {
        func_8013E7EC(arg0);
    } else {
        arg0->unk80 = 9;
        arg0->unk7F = 9;
        arg0->unk5C = arg0->unk88->unk24;
        Obj_Countdown_800558AC(arg0, 0x3C);
    }
    D_80143160 = 0;
}
