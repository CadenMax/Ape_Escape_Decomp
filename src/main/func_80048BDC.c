#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8  unk8;
} Struct800E6A10;

extern Struct800E6A10 D_800E6A10;

typedef struct {
    u8 pad[0x8260];
    s16 unk8260;
    s16 unk8262;
    s16 unk8264;
    s16 unk8266;
    s16 unk8268;
    s16 unk826A;
    s16 unk826C;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

void func_80048BDC(void) {
    if (D_800E6A10.unk8 != 0) {
        D_800E6A10.unk8--;
        D_800E6A10.unk0 = -D_800E6A10.unk0;
        D_800E6A10.unk2 = -D_800E6A10.unk2;
        D_800E6A10.unk4 = -D_800E6A10.unk4;
        if (D_800E6A10.unk8 < 4) {
            D_800E6A10.unk0 = D_800E6A10.unk0 / 2;
            D_800E6A10.unk2 = D_800E6A10.unk2 / 2;
            D_800E6A10.unk4 = D_800E6A10.unk4 / 2;
        }
        D_800EC410.unk8260 += D_800E6A10.unk0;
        D_800EC410.unk8262 += D_800E6A10.unk2;
        D_800EC410.unk8264 += D_800E6A10.unk4;
        D_800EC410.unk8268 += D_800E6A10.unk0 * 3 / 2;
        D_800EC410.unk826A += D_800E6A10.unk2 * 3 / 2;
        D_800EC410.unk826C += D_800E6A10.unk4 * 3 / 2;
    }
}
