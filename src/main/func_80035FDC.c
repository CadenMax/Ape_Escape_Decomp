#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0xEC - 0x30];
    u16 unkEC;
    char padEE[0xF4 - 0xEE];
    u16 unkF4;
    char padF6[0x12C - 0xF6];
    s32 unk12C;
    s32 unk130;
    s32 unk134;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033A0C(void);
extern s32 func_80033240(s32 a);

void func_80035FDC(void) {
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->unkF4;
    if (func_80033A0C() != 0) {
        D_800B4DC8_curMonkey->unk12C = D_800B4DC8_curMonkey->unk24;
        D_800B4DC8_curMonkey->unk130 = D_800B4DC8_curMonkey->unk28;
        D_800B4DC8_curMonkey->unk134 = D_800B4DC8_curMonkey->unk2C;
    }
    func_80033240(0x1A);
}
