#include "ctx.h"

typedef struct UnkB4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0x96 - 0x79];
    s16 unk96;
    u8 pad98[0xEC - 0x98];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x128 - 0xF6];
    s16 unk128;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern void func_80036B44(void);
extern void func_800331D0();
extern void func_8003B8A0(s16, s16, s16 *);
extern s32 func_800355FC();

s32 func_80035A10(void) {
    s16 sp10;
    s32 ret;

    if (D_800B4DC8_curMonkey->unk78 != 0x1D) {
        func_80036B44();
    }
    D_800B4DC8_curMonkey->unk78 = 0x1D;
    func_800331D0();
    func_8003B8A0(D_800B4DC8_curMonkey->unkF4, D_800B4DC8_curMonkey->unkF2, &sp10);
    ret = func_800355FC();
    D_800B4DC8_curMonkey->unk128 = sp10;
    D_800B4DC8_curMonkey->unk96 = 0;
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->unkF4;
    if (ret == 0) {
        return 1;
    }
    return 1;
}
