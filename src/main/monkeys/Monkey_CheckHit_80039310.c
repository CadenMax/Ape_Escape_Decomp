#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Obj_ContactKind_80039304(Monkey *arg0);
extern s32 Monkey_IsIdleOrLooking_80033B30(void);

s32 Monkey_CheckHit_80039310(void) {
    s32 kind;
    u8 mode;

    kind = Obj_ContactKind_80039304(D_800B4DC8_curMonkey);
    mode = D_800B4DC8_curMonkey->action;
    if (((mode == 0x1E) || (mode == 0x20)) && (kind == 8)) {
        D_800B4DC8_curMonkey->hitKind = 0;
        goto ret0;
    }
    D_800B4DC8_curMonkey->hitKind = kind;
    if ((kind == 8) || (kind == 1) || (kind == 0xB) || (kind == 0xA)) {
        return 1;
    }
    if (kind != 3) {
        return 0;
    }
    if ((D_800B4DC8_curMonkey->action != 2) && (Monkey_IsIdleOrLooking_80033B30() == 0) && !(D_800B4DC8_curMonkey->edgeFlags & 0x8000)) {
        goto ret0;
    }
    if (D_800B4DC8_curMonkey->bodyHitCooldown <= 0) {
        return 1;
    }
ret0:
    return 0;
}
