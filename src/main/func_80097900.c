#include "ctx.h"

typedef struct Big {
    u8 pad0[0x812E];
    u16 unk812E;
} Big;

extern Big D_800EC410;
extern u8 D_800B3980[];
extern s32 D_800DFE8C;

extern void func_8007B3B8(s32);

s32 func_80097900(void) {
    D_800DFE8C |= 1 << D_800B3980[D_800EC410.unk812E - 0x5C];
    switch (D_800EC410.unk812E) {
    case 92:
        func_8007B3B8(4);
        break;
    case 93:
        func_8007B3B8(8);
        break;
    case 94:
        func_8007B3B8(0x10);
        break;
    case 95:
        func_8007B3B8(0x20);
        break;
    case 96:
        func_8007B3B8(0x40);
        break;
    case 97:
        func_8007B3B8(0x80);
        break;
    case 98:
        func_8007B3B8(1);
        break;
    }
    return 0;
}
