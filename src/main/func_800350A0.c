#include "ctx.h"

typedef struct UnkB4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0xEC - 0x79];
    u16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2[6];
    u8 padFE[0x228 - 0xFE];
    s32 unk228;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 func_800355FC();
extern s32 func_80033A0C(void);
extern s32 func_80033C54(void);

void func_800350A0(s16 arg0) {
    s32 i;
    u8 state;

    for (i = 5; i > 0; i--) {
        D_800B4DC8_curMonkey->unkF2[i] = D_800B4DC8_curMonkey->unkF2[i - 1];
    }
    D_800B4DC8_curMonkey->unkF2[0] = arg0;
    func_800355FC();
    if ((func_80033C54() == 0) || ((D_800B4DC8_curMonkey->unk228 & 1) == 0)) {
        state = D_800B4DC8_curMonkey->unk78;
        if ((state != 9) && (state != 0x1A) && (state != 0x35)) {
            if ((D_800B4DC8_curMonkey->unk228 & 0x200) == 0) {
                if (func_80033A0C() == 0) {
                    return;
                }
            }
        }
    }
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->unkF2[1];
}
