#include "ctx.h"

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 pad1[5];
} StructBAF60;

extern StructBAF60 D_800BAF60;

void func_8006E08C(void) {
    s32 i;
    u8 *p;

    i = 7;
    p = (u8 *)&D_800BAF60;
    __asm__("" : "=r"(p) : "0"(p));
    p = p + 0x54;
    do {
        p[6] = 0;
        i -= 1;
        p -= 0xC;
    } while (i >= 0);
}
