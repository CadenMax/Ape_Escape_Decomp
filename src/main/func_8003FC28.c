#include "ctx.h"

typedef struct UnkStruct800B4DC8 {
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
    char pad98[0x128 - 0x98];
    u16 unk128;
    char pad12A[0x228 - 0x12A];
    s32 unk228;
} UnkStruct800B4DC8;

extern UnkStruct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_80036194(void);

void func_8003FC28(void) {
    D_800B4DC8_curMonkey->unk96++;
    if (D_800B4DC8_curMonkey->unk96 < D_800B4DC8_curMonkey->unk128) {
        if (D_800B4DC8_curMonkey->unk228 & 2) {
            D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72;
        }
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
    } else {
        func_80036194();
    }
}
