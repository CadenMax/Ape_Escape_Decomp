#include "ctx.h"
typedef struct Struct4DC8 {
    u8 pad0[0x79];
    u8 unk79;
    u8 pad7A[0x248 - 0x7A];
    u32 unk248;
} Struct4DC8;
extern Struct4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033020(void);

s32 func_80039BB0(void) {
    s32 one;
    if ((D_800B4DC8_curMonkey->unk79 == (one = 1) && func_80033020() - ((u8 *)D_800B4DC8_curMonkey)[0x249] < 2) || ((D_800B4DC8_curMonkey->unk248 >> 19) & 1)) {
        return 0x1C0;
    }
    if (D_800B4DC8_curMonkey->unk79 == 0) {
        return 0;
    } else if (D_800B4DC8_curMonkey->unk79 == one) {
        return 0x380;
    }
}
