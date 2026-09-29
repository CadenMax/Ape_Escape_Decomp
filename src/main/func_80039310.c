#include "ctx.h"

typedef struct Unk800B4DC8 {
    char pad0[0x78];
    u8 unk78;
    char pad79[0x124 - 0x79];
    s16 unk124;
    s16 unk126;
    char pad128[0x228 - 0x128];
    s32 unk228;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80039304(Unk800B4DC8 *arg0);
extern s32 func_80033B30(void);

s32 func_80039310(void) {
    s32 state;
    u8 mode;

    state = func_80039304(D_800B4DC8_curMonkey);
    mode = D_800B4DC8_curMonkey->unk78;
    if (((mode == 0x1E) || (mode == 0x20)) && (state == 8)) {
        D_800B4DC8_curMonkey->unk126 = 0;
        goto ret0;
    }
    D_800B4DC8_curMonkey->unk126 = state;
    if ((state == 8) || (state == 1) || (state == 0xB) || (state == 0xA)) {
        return 1;
    }
    if (state != 3) {
        return 0;
    }
    if ((D_800B4DC8_curMonkey->unk78 != 2) && (func_80033B30() == 0) && !(D_800B4DC8_curMonkey->unk228 & 0x8000)) {
        goto ret0;
    }
    if (D_800B4DC8_curMonkey->unk124 <= 0) {
        return 1;
    }
ret0:
    return 0;
}
