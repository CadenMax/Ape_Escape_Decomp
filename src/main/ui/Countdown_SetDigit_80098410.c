#include "ctx.h"

typedef struct UnkStruct800E0880 {
    s8  unk0;
    u8  unk1;
    s16 unk2;
    u8  unk4;
    u8  unk5;
    u8  unk6;
    u8  unk7;
    s16 unk8;
    s16 unkA;
} UnkStruct800E0880;

extern UnkStruct800E0880 D_800E0880_countdown;

void Countdown_SetDigit_80098410(s32 digit) {
    D_800E0880_countdown.unk0 = digit;
    D_800E0880_countdown.unk1 = 0x10;
    D_800E0880_countdown.unk2 = 0xFA;
    D_800E0880_countdown.unk4 = (digit - 2) << 5;
    D_800E0880_countdown.unk5 = 0x60;
    D_800E0880_countdown.unk6 = 0x1F;
    D_800E0880_countdown.unk7 = 0x1F;
    D_800E0880_countdown.unk8 = 0x7DAD;
    D_800E0880_countdown.unkA = 0x3B;
    if (digit == 1) {
        D_800E0880_countdown.unk4 = 0x60;
        D_800E0880_countdown.unk6 = 0x9F;
    }
}
