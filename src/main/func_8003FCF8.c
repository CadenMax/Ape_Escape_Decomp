#include "ctx.h"

typedef struct UnkStruct8003FCF8 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x92 - 0x30];
    s16 unk92;
    char unk94[0xE4 - 0x94];
    s16 unkE4;
} UnkStruct8003FCF8;

extern UnkStruct8003FCF8 *D_800B4DC8_curMonkey;
extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void func_80035DF8(void);

void func_8003FCF8(void) {
    UnkStruct8003FCF8 *p;
    s32 temp;
    s32 res;

    p = D_800B4DC8_curMonkey;
    temp = p->unkE4 + (p->unk92 * 6) * p->unk92;
    p->unk28 = temp;
    res = func_80043420(p->unk24, temp + 0x32, p->unk2C);
    if (res < p->unk28) {
        func_80035DF8();
        D_800B4DC8_curMonkey->unk28 = res;
    }
    D_800B4DC8_curMonkey->unk92++;
}
