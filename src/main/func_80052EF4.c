#include "ctx.h"

typedef struct Struct80052EF4Sub {
    u16 unk0;
} Struct80052EF4Sub;

typedef struct Struct80052EF4 {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Struct80052EF4Sub *unk88;
} Struct80052EF4;

extern s8 D_800E78AD[];
extern void Obj_Countdown_800558AC(Struct80052EF4 *, s32);

void func_80052EF4(Struct80052EF4 *arg0) {
    s32 var;

    arg0->unk80 = 5;
    arg0->unk7F = 0;
    arg0->unk5C = arg0->unk88->unk0;
    var = 0x32;
    if (D_800E78AD[0] != 0) {
        var = D_800E78AD[0];
    }
    Obj_Countdown_800558AC(arg0, var);
}
