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

void Banana_CaptionSetText_801069D8(Struct801069D8 *self, s32 text) {
    void *buf;

    if (text != 0) {
        buf = self->unk2C2C;
        self->unk2C54 = text;
        self->unk2C58 = text;
        func_80107880(buf, text + 9);
        self->unk2C5F = func_801078D0(buf) >> 1;
        Banana_CaptionLayout_80106920(self);
        Banana_CaptionBuildGlyphs_80106DF0(self);
        self->unk2C5C = 0;
        self->unk2C5D = 0;
        self->unk2C5E = 0;
        self->unk2C60 = 0;
    }
}
