#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad1[0x6];
    u16 unk2C;
    u8 pad2[0x2E];
    s16 unk5C;
    u8 pad3[0x20];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad4[0x7];
    struct Unk88 *unk88;
    u8 pad5[0xA];
    u16 unk96;
    u8 pad6[0x10];
    s16 unkA8;
    u8 pad7[0x6];
    s16 unkB0;
    u8 pad8[0x2E];
    s32 unkE0;
} UnkStructArg0;

extern s32 func_80055390(UnkStructArg0 *arg0, s32 arg1);
extern void func_80052EF4(UnkStructArg0 *arg0);

void func_80053508(UnkStructArg0 *arg0) {
    u8 temp_v1;

    if (func_80055390(arg0, 0) != 0) {
        temp_v1 = arg0->unk80;
        if ((temp_v1 != 5) && (temp_v1 != 0xA) && (temp_v1 != 0xB) && (temp_v1 != 0xC)) {
            func_80052EF4(arg0);
            arg0->unkB0 = 0x5B;
        }
    }
}
