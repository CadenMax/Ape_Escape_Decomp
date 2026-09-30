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

extern UnkStruct800E0880 D_800E0880;

void Countdown_SetDigit_80098410(s32 arg0) {
    D_800E0880.unk0 = arg0;
    D_800E0880.unk1 = 0x10;
    D_800E0880.unk2 = 0xFA;
    D_800E0880.unk4 = (arg0 - 2) << 5;
    D_800E0880.unk5 = 0x60;
    D_800E0880.unk6 = 0x1F;
    D_800E0880.unk7 = 0x1F;
    D_800E0880.unk8 = 0x7DAD;
    D_800E0880.unkA = 0x3B;
    if (arg0 == 1) {
        D_800E0880.unk4 = 0x60;
        D_800E0880.unk6 = 0x9F;
    }
}
