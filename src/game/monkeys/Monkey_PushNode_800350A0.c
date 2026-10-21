#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_RefreshNodeDest_800355FC();
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsJumping_80033C54(void);

void Monkey_PushNode_800350A0(s16 node) {
    s32 i;
    u8 act;

    for (i = 5; i > 0; i--) {
        D_800B4DC8_curMonkey->nodeHistory[i] = D_800B4DC8_curMonkey->nodeHistory[i - 1];
    }

    D_800B4DC8_curMonkey->nodeHistory[0] = node;
    Monkey_RefreshNodeDest_800355FC();

    if ((Monkey_IsJumping_80033C54() == 0) || ((D_800B4DC8_curMonkey->edgeFlags & 1) == 0)) {
        act = D_800B4DC8_curMonkey->action;
        if ((act != 9) && (act != 0x1A) && (act != 0x35)) {
            if ((D_800B4DC8_curMonkey->edgeFlags & 0x200) == 0) {
                if (Monkey_StageKind368OrRoom46_80033A0C() == 0) {
                    return;
                }
            }
        }
    }

    D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[1];
}
