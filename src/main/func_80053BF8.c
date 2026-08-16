#include "ctx.h"

typedef struct {
    u16 unk0;
} Struct80053BF8_Inner;

typedef struct {
    u8 pad[0x5C];
    u16 unk5C;
    u8 pad2[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad3[7];
    Struct80053BF8_Inner *unk88;
} Struct80053BF8;

extern void func_80055694(Struct80053BF8 *a0, s32 a1, s32 a2);

void func_80053BF8(Struct80053BF8 *arg0) {
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = arg0->unk88->unk0;
    func_80055694(arg0, 8, 0);
}
