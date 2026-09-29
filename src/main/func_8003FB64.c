#include "ctx.h"

typedef struct Unk80B4DC8 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x70 - 0x30];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    char pad76[0x96 - 0x76];
    s16 unk96;
    char pad98[0x228 - 0x98];
    s32 unk228;
} Unk80B4DC8;

extern Unk80B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_8003518C(void);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern void func_800378E0(void);

s32 func_8003FB64(void) {
    if (func_8003518C() != 0) {
        Monkey_SelectNode_8003B094(1, 1);
        func_800378E0();
    } else {
        if (D_800B4DC8_curMonkey->unk228 & 2) {
            D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72;
        }
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
    }
    if (D_800B4DC8_curMonkey->unk96 < 0x1E) {
        D_800B4DC8_curMonkey->unk96 = D_800B4DC8_curMonkey->unk96 + 1;
    }
}
