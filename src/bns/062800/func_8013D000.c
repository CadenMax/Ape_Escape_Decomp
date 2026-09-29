#include "ctx.h"

typedef struct UnkE4 {
    u8 unk0[0xE4];
} UnkE4;

extern UnkE4 D_800E6A20_zako[];

extern s32 func_800569E4(s32, s32);
extern void func_80051EB8(UnkE4 *, s32);

void func_8013D000(s32 arg0) {
    s32 idx;

    idx = func_800569E4(0x64, 1);
    if (idx != -1) {
        func_80051EB8(&D_800E6A20_zako[idx], 0);
    }
    idx = func_800569E4(0x65, 1);
    if (idx != -1) {
        func_80051EB8(&D_800E6A20_zako[idx], 0);
    }
    idx = func_800569E4(0x51, 1);
    if (idx != -1) {
        func_80051EB8(&D_800E6A20_zako[idx], 0);
    }
}
