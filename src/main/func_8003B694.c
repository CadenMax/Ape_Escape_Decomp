#include "ctx.h"

typedef struct Pair {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Pair;

typedef struct Thing {
    char pad0[0x4A];
    s16 unk4A;
    char pad4C[0xEC - 0x4C];
    s16 unkEC;
    char padEE[0x224 - 0xEE];
    s16 unk224;
    s16 unk226;
    u32 unk228;
    char pad22C[0x248 - 0x22C];
    s32 unk248;
} Thing;

extern Thing *D_800B4DC8_curMonkey;
extern Pair *D_800B4DDC;
extern s16 D_800B4DE0;

extern s32 func_80033A0C(void);
extern s32 func_80038628(s16, s16);

void func_8003B694(s16 arg0, s16 arg1) {
    s32 min;
    s32 max;
    s32 i;

    if (func_80038628(arg0, arg1) == 0) {
        return;
    }

    if (arg0 < arg1) {
        min = arg0;
        max = arg1;
    } else {
        max = arg0;
        min = arg1;
    }

    if (D_800B4DC8_curMonkey->unk224 == arg0 && D_800B4DC8_curMonkey->unk226 == arg1) {
        return;
    }

    D_800B4DC8_curMonkey->unk228 = 0;
    D_800B4DC8_curMonkey->unk224 = arg0;
    D_800B4DC8_curMonkey->unk226 = arg1;

    for (i = 0; i < D_800B4DE0; i++) {
        if (min < D_800B4DDC[i].unk0) {
            break;
        }
        if (D_800B4DDC[i].unk0 == min) {
            if (max < D_800B4DDC[i].unk2) {
                break;
            }
            if (D_800B4DDC[i].unk2 == max) {
                D_800B4DC8_curMonkey->unk228 = D_800B4DDC[i].unk4;
                break;
            }
        }
    }

    if (func_80033A0C() != 0 || (D_800B4DC8_curMonkey->unk228 & 0x2000000)) {
        D_800B4DC8_curMonkey->unk4A = -0x4000;
    } else {
        D_800B4DC8_curMonkey->unk4A = -0x8000;
    }

    if (D_800B4DC8_curMonkey->unk228 & 0x200) {
        D_800B4DC8_curMonkey->unkEC = arg0;
    }

    if (D_800B4DC8_curMonkey->unk228 & 0x2000) {
        D_800B4DC8_curMonkey->unk248 = D_800B4DC8_curMonkey->unk248 & 0xFF7FFFFF;
    } else {
        D_800B4DC8_curMonkey->unk248 = D_800B4DC8_curMonkey->unk248 | 0x800000;
    }

    if (D_800B4DC8_curMonkey->unk228 & 0x4000000) {
        D_800B4DC8_curMonkey->unk248 = D_800B4DC8_curMonkey->unk248 & 0xFFFBFFFF;
    } else {
        D_800B4DC8_curMonkey->unk248 = D_800B4DC8_curMonkey->unk248 | 0x40000;
    }
}
