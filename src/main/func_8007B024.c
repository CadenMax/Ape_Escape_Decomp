#include "ctx.h"

typedef struct {
    u8 pad[0x88];
    s8 unk88;
    s8 unk89;
    s8 unk8A;
    s8 unk8B;
    u8 pad8C[0x15];
    s8 unkA1;
    s8 unkA2;
} Struct800F51E0;

typedef struct {
    u8 pad[0x812E];
    u16 unk812E;
} Struct800EC410;

extern Struct800F51E0 D_800F51E0_gadgets;
extern Struct800EC410 D_800EC410;
extern s8 D_800F526B;

extern s32 func_8007CA38(s32);

s32 func_8007B024(s32 arg0) {
    s32 ret;

    ret = arg0;
    func_8007CA38(arg0);
    D_800F51E0_gadgets.unk88 = -1;
    D_800F51E0_gadgets.unk89 = -1;
    D_800F51E0_gadgets.unk8A = -1;
    D_800F51E0_gadgets.unk8B = -1;

    switch (D_800EC410.unk812E) {
    case 0x5C:
        D_800F526B = 2;
        ret = 2;
        break;
    case 0x5D:
        D_800F526B = 3;
        ret = 3;
        break;
    case 0x5E:
        D_800F526B = 4;
        ret = 4;
        break;
    case 0x5F:
        D_800F526B = 5;
        ret = 5;
        break;
    case 0x60:
        D_800F526B = 6;
        ret = 6;
        break;
    case 0x61:
        D_800F526B = 7;
        ret = 7;
        break;
    case 0x62:
        D_800F526B = 0;
        ret = 0;
        break;
    case 0x63:
    case 0x64:
        ret = 0;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unk8B = 1;
        break;
    case 0x65:
        ret = 0;
        D_800F51E0_gadgets.unk89 = 3;
        D_800F51E0_gadgets.unk8A = 7;
        D_800F51E0_gadgets.unk8B = 1;
        D_800F51E0_gadgets.unkA1 = 9;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unkA2 = 5;
        break;
    case 0x66:
        ret = 0;
        D_800F51E0_gadgets.unk89 = 2;
        D_800F51E0_gadgets.unk8A = 4;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unk8B = 1;
        break;
    case 0x67:
        ret = 0;
        D_800F51E0_gadgets.unk89 = 6;
        D_800F51E0_gadgets.unk8A = 7;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unk8B = 1;
        break;
    }
    return ret;
}