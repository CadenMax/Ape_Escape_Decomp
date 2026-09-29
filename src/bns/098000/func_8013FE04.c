#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 unk_00[0xE4];
} Unk800E6A20;

extern Unk800E6A20 D_800E6A20_zako[];

extern s32 func_800569E4(s32, s32);
extern void func_80051EB8(Unk800E6A20 *, s32);

void func_8013FE04(void) {
    s32 temp_v0;

    temp_v0 = func_800569E4(0x22, 1);
    if (temp_v0 != -1) {
        func_80051EB8(&D_800E6A20_zako[temp_v0], 0);
    }
}
