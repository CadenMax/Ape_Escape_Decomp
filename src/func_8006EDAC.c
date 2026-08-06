#include "ctx.h"

typedef struct {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[5];
} Struct800F50D0;

extern Struct800F50D0 D_800F50D0[];
extern u8 D_800B1C54;

void func_8006EDAC(void) {
    s32 var_v1;
    u8 *base;
    Struct800F50D0 *var_v0;

    var_v1 = 7;
    base = (u8 *)D_800F50D0;
    __asm__("" : "=r"(base) : "0"(base));
    var_v0 = (Struct800F50D0 *)(base + 0x70);
    do {
        var_v0->unkA = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
    D_800B1C54 = 0;
}
