#include "ctx.h"

typedef struct Struct80056C78 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x86 - 0x30];
    s16 unk86;
    char unk88[0xD0 - 0x88];
    s32 unkD0;
    char unkD4[0xE0 - 0xD4];
    u32 unkE0;
} Struct80056C78;

extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);

s16 func_80056C78(Struct80056C78 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (!((arg0->unkE0 >> 8) & 1)) {
        arg0->unk86 = func_80043420(arg0->unk24 + arg1, arg0->unk28 + arg2, arg0->unk2C + arg3);
        arg0->unkD0 = *(s32 *)0x1F8003FC;
        arg0->unkE0 |= 0x100;
    }
    return arg0->unk86;
}
