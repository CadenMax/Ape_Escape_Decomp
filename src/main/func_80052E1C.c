#include "ctx.h"

typedef struct Struct80052E1C {
    char pad0[0x24];
    s16 unk24;
    char pad26[0x28 - 0x26];
    s16 unk28;
    char pad2A[0x2C - 0x2A];
    s16 unk2C;
    char pad2E[0x46 - 0x2E];
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0xA8 - 0x8C];
    s16 unkA8;
    char padAA[0xB4 - 0xAA];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    u32 unkE0;
} Struct80052E1C;

extern s8 D_800E78AD;
extern void Obj_PlaySE_80055424(Struct80052E1C *, s32);
extern void Obj_Countdown_800558AC(Struct80052E1C *, s32);
extern s32 func_8005830C(Struct80052E1C *, s32);
extern s32 func_80058240(Struct80052E1C *, s32, s32, s32, s32, s32, s32);

void func_80052E1C(Struct80052E1C *arg0) {
    s32 temp;
    s32 var_a1;

    temp = func_8005830C(arg0, 0);
    if (temp == 6) {
        arg0->unk80 = temp;
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 &= ~0x10000;
        arg0->unkA8 = 0x140;
        Obj_PlaySE_80055424(arg0, 0x5F);
        var_a1 = 0x32;
        if (D_800E78AD != 0) {
            var_a1 = D_800E78AD;
        }
        Obj_Countdown_800558AC(arg0, var_a1);
    }
    arg0->unkB4 = func_80058240(arg0, 0x78, arg0->unk24, (s16) (arg0->unk28 - (arg0->unk46 >> 1)), arg0->unk2C, arg0->unk48, arg0->unk4A);
}
