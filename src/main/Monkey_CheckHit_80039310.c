#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Obj_ContactKind_80039304(Monkey *arg0);
extern s32 Monkey_IsIdleOrLooking_80033B30(void);

s32 Monkey_CheckHit_80039310(void) {
    s32 state;
    u8 mode;

    state = Obj_ContactKind_80039304(D_800B4DC8_curMonkey);
    mode = D_800B4DC8_curMonkey->action;
    if (((mode == 0x1E) || (mode == 0x20)) && (state == 8)) {
        D_800B4DC8_curMonkey->hitKind = 0;
        goto ret0;
    }
    D_800B4DC8_curMonkey->hitKind = state;
    if ((state == 8) || (state == 1) || (state == 0xB) || (state == 0xA)) {
        return 1;
    }
    if (state != 3) {
        return 0;
    }
    if ((D_800B4DC8_curMonkey->action != 2) && (Monkey_IsIdleOrLooking_80033B30() == 0) && !(D_800B4DC8_curMonkey->edgeFlags & 0x8000)) {
        goto ret0;
    }
    if (D_800B4DC8_curMonkey->unk124 <= 0) {
        return 1;
    }
ret0:
    return 0;
}
