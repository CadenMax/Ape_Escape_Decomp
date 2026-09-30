#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_RefreshNodeDest_800355FC();
extern s32 func_80033A0C(void);
extern s32 Monkey_IsJumping_80033C54(void);

void Monkey_PushNode_800350A0(s16 arg0) {
    s32 i;
    u8 state;

    for (i = 5; i > 0; i--) {
        D_800B4DC8_curMonkey->nodeHistory[i] = D_800B4DC8_curMonkey->nodeHistory[i - 1];
    }
    D_800B4DC8_curMonkey->nodeHistory[0] = arg0;
    Monkey_RefreshNodeDest_800355FC();
    if ((Monkey_IsJumping_80033C54() == 0) || ((D_800B4DC8_curMonkey->edgeFlags & 1) == 0)) {
        state = D_800B4DC8_curMonkey->action;
        if ((state != 9) && (state != 0x1A) && (state != 0x35)) {
            if ((D_800B4DC8_curMonkey->edgeFlags & 0x200) == 0) {
                if (func_80033A0C() == 0) {
                    return;
                }
            }
        }
    }
    D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[1];
}
