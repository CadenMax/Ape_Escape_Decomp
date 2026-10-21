#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];
extern Game D_800EC410_game;

extern void Monkey_RestartAnim_800331D0(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Monkey_IsSwimming_80033C20(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_StartEdgeAction_80036CF0(void);
extern s32 Monkey_IsJumping_80033C54(void);
extern s32 Monkey_PickAttack_800373AC(void);
extern void Monkey_Splash_80039268(void);

void Monkey_DecideAlert_80037570(void) {
    u16 rnd;
    u8 flag;
    u8 cond;
    u8 c;

    c = D_800B4DC8_curMonkey->action;
    flag = 0;

    if (c == 0xC || c == 0x24) {
        flag = 1;
    }

    if ((D_800B4DC8_curMonkey->flags.w >> 20) & 1) {
        return;
    }

    if (D_800B4DC8_curMonkey->alerted == 0) {
        D_800B4DC8_curMonkey->flags.b[1] = 0;
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0 && D_800EC410_game.transitionReq.b != 3) {
        if (D_800B4DC8_curMonkey->action == 0xB) {
            Monkey_RestartAnim_800331D0();
        } else {
            Monkey_SetAction_80033240(0xB);
        }

        return;
    }

    D_800B4DC8_curMonkey->alerted = 1;
    cond = (u32)(D_800B4DC8_curMonkey->targetDist - 300) < 1201;
    if (Monkey_StageKind368OrRoom46_80033A0C() == 0 && D_800B4DC8_curMonkey->action == 0xB && cond != 0) {
        Monkey_RestartAnim_800331D0();
    } else if (((D_800B4DC8_curMonkey->flags.w >> 26) & 1) && cond != 0) {
        Monkey_SetAction_80033240(0xB);
    } else if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 3) & 1) &&
               D_800B4DC8_curMonkey->shotsLeft > 0) {
        Monkey_RestartAnim_800331D0();
    } else {
        if (Monkey_StartEdgeAction_80036CF0() != 0) {
            if (flag != 0 && Monkey_IsSwimming_80033C20() == 0) {
                Monkey_Splash_80039268();
            }

            return;
        }

        if (Monkey_ActionRunning_80033A5C() != 0) {
            c = D_800B4DC8_curMonkey->action;
            if (c == 3 || c == 8) {
                return;
            }
        }

        if (((D_800B4DC8_curMonkey->flags.w >> 23) & 1) && D_800B4DC8_curMonkey->action == 3 &&
            Monkey_PickAttack_800373AC() != 100) {
            return;
        }

        c = D_800B4DC8_curMonkey->action;
        if (c == 8 || c == 0x23 || c == 0x39 || D_800B4DC8_curMonkey->turnSteps > 0) {
            Monkey_SetAction_80033240(3);
        } else {
            rnd = Monkey_Rand_80032E50() % 100;
            if (rnd < 30) {
                Monkey_SetAction_80033240(8);
            } else {
                Monkey_SetAction_80033240(3);
            }
        }
    }

    if (Monkey_IsJumping_80033C54() == 0) {
        c = D_800B4DC8_curMonkey->action;
        if (c != 9 && c != 0x1A && c != 0x35 && !(D_800B4DC8_curMonkey->edgeFlags & 0x200) &&
            Monkey_StageKind368OrRoom46_80033A0C() == 0) {
            D_800B4DC8_curMonkey->avoidNode = -1;
        }
    }

    if (flag != 0 && Monkey_IsSwimming_80033C20() == 0) {
        Monkey_Splash_80039268();
    }
}
