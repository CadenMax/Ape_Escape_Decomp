#include "ctx.h"

typedef struct Struct800B4DC8 {
    u8 unk0[0xF2];
    u16 unkF2;
    u16 unkF4;
    u16 unkF6;
    u16 unkF8;
    u16 unkFA;
    u16 unkFC;
    u16 unkFE;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;

s32 func_80035624(void) {
    if (D_800B4DC8_curMonkey->unkF2 == D_800B4DC8_curMonkey->unkF4) {
        if (D_800B4DC8_curMonkey->unkF2 == D_800B4DC8_curMonkey->unkF6) {
            return 1;
        }
    } else if ((D_800B4DC8_curMonkey->unkF2 == D_800B4DC8_curMonkey->unkF6) &&
               (*(s32 *)&D_800B4DC8_curMonkey->unkF4 == *(s32 *)&D_800B4DC8_curMonkey->unkF8) &&
               (D_800B4DC8_curMonkey->unkF8 == D_800B4DC8_curMonkey->unkFC)) {
        return 1;
    }
    if (D_800B4DC8_curMonkey->unkF2 == D_800B4DC8_curMonkey->unkF8) {
        if (D_800B4DC8_curMonkey->unkF4 == D_800B4DC8_curMonkey->unkFA) {
            if (D_800B4DC8_curMonkey->unkF6 == D_800B4DC8_curMonkey->unkFC) {
                return 1;
            }
        }
    }
    return 0;
}
