#include "ctx.h"

typedef struct Struct80052F48Entry {
    u16 unk0;
    u16 unk2;
} Struct80052F48Entry;

typedef struct Struct80052F48 {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7E - 0x5E];
    u8 unk7E;
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Struct80052F48Entry *unk88;
} Struct80052F48;

extern void Obj_PlaySE_80055424(Struct80052F48 *, s32);
extern void func_80057524(Struct80052F48 *, s32, s32, s32, s32);

void func_80052F48(Struct80052F48 *arg0) {
    s32 temp;
    s32 var_v1;
    s32 var_a1;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if (arg0->unk7E == 3) {
        var_v1 = 4;
        var_a1 = 0;
    } else {
        var_v1 = 8;
        var_a1 = 3;
    }
    if ((temp < 0xD) && ((temp % var_v1) == var_a1)) {
        Obj_PlaySE_80055424(arg0, 0x45);
        func_80057524(arg0, 4, 0, 0, 0);
    }
}
