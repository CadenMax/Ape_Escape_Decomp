#include "ctx.h"

typedef struct Struct801069D8 {
    u8 unk0[0x2C2C];
    u8 unk2C2C[0x28];
    s32 unk2C54;
    s32 unk2C58;
    u8 unk2C5C;
    u8 unk2C5D;
    u8 unk2C5E;
    u8 unk2C5F;
    u8 unk2C60;
} Struct801069D8;

extern void func_80107880(void *, s32);
extern u32 func_801078D0(void *);
extern void Banana_CaptionLayout_80106920(Struct801069D8 *);
extern void Banana_CaptionBuildGlyphs_80106DF0(Struct801069D8 *);

void Banana_CaptionSetText_801069D8(Struct801069D8 *arg0, s32 arg1) {
    void *temp;

    if (arg1 != 0) {
        temp = arg0->unk2C2C;
        arg0->unk2C54 = arg1;
        arg0->unk2C58 = arg1;
        func_80107880(temp, arg1 + 9);
        arg0->unk2C5F = func_801078D0(temp) >> 1;
        Banana_CaptionLayout_80106920(arg0);
        Banana_CaptionBuildGlyphs_80106DF0(arg0);
        arg0->unk2C5C = 0;
        arg0->unk2C5D = 0;
        arg0->unk2C5E = 0;
        arg0->unk2C60 = 0;
    }
}
