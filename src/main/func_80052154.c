#include "ctx.h"

typedef struct Unk8013F124 {
    char unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    char unk68[0x17];
    s8 unk7F;
    char unk80[0x8];
    s32 *unk88;
} Unk8013F124;

extern s32 *func_800520C8(Unk8013F124 *, s32);

void func_80052154(Unk8013F124 *arg0, s32 arg1) {
    s32 *temp_v0;

    temp_v0 = func_800520C8(arg0, arg1);
    if (temp_v0 != 0) {
        arg0->unk88 = temp_v0;
        arg0->unk5C = 0;
        arg0->unk7F = 0;
    }
}
