#include "ctx.h"

typedef struct Node {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0xA];
} Node;

typedef struct Thing {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[0x8];
    s16 unkE;
} Thing;

extern Node *D_800B4E24;

s32 func_8008FBB0(Thing *arg0, s16 arg1, s16 arg2) {
    if (arg0->unkE < 0) {
        return 0;
    }
    if (arg1 >= 8 && arg1 <= 15) {
        arg0->unk2 += arg2;
        D_800B4E24[arg0->unkE].unk12 += arg2;
    }
    switch (arg1) {
    case 0:
    case 5:
    case 8:
    case 13:
        arg0->unk0 += arg2;
        D_800B4E24[arg0->unkE].unk10 += arg2;
        break;
    case 1:
    case 4:
    case 9:
    case 12:
        arg0->unk0 -= arg2;
        D_800B4E24[arg0->unkE].unk10 -= arg2;
        break;
    case 2:
    case 7:
    case 10:
    case 15:
        arg0->unk4 -= arg2;
        D_800B4E24[arg0->unkE].unk14 -= arg2;
        break;
    case 3:
    case 6:
    case 11:
    case 14:
        arg0->unk4 += arg2;
        D_800B4E24[arg0->unkE].unk14 += arg2;
        break;
    }
    return 0;
}
