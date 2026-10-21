#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];

extern void Monkey_RestartAnim_800331D0(void);
extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Monkey_IsSwimming_80033C20(void);
extern void Monkey_DecideAlert_80037570(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsLookEnd_80033BBC(void);
extern s32 Monkey_IsJumping_80033C54(void);
extern s32 Monkey_StartEdgeAction_80036CF0(void);
extern void Monkey_StartIdle_80036320(void);
extern void Monkey_StartAction17_8003643C(void);
extern void Monkey_Splash_80039268(void);

void Monkey_DecideCalm_80037928(void) {
    Monkey *p;
    u16 rnd;
    u8 flag;
    u8 cond;
    u8 c;

    cond = D_800B4DC8_curMonkey->alerted == 1;
    c = D_800B4DC8_curMonkey->action;
    flag = 0;

    if (c == 0xC || c == 0x24) {
        flag = 1;
    }

    if ((D_800B4DC8_curMonkey->flags.w >> 20) & 1) {
        return;
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        Monkey_DecideAlert_80037570();
        return;
    }

    D_800B4DC8_curMonkey->alerted = 0;
    p = D_800B4DC8_curMonkey;
    if (((D_800AEA20_monkeyActionInfo[p->action].flags >> 3) & 1) && p->shotsLeft > 0) {
        Monkey_RestartAnim_800331D0();
    } else if (Monkey_StartEdgeAction_80036CF0() == 0) {
        p = D_800B4DC8_curMonkey;
        if (D_800B4DB0_monParams[p->id].speed1 == 0 && D_800B4DB0_monParams[p->id].speed2 == 0) {
            if (D_800B4DB0_monParams[p->id].sight[3] < p->targetDist &&
                (u16)(Monkey_Rand_80032E50() % 100) >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].idleChance) {
                Monkey_SetAction_80033240(0);
            } else {
                Monkey_StartIdle_80036320();
            }
        } else if (D_800B4DC8_curMonkey->turnSteps > 0) {
            Monkey_SetAction_80033240(2);
        } else {
            c = D_800B4DC8_curMonkey->action;
            if (c == 0x19) {
                Monkey_SetAction_80033240(0x18);
            } else if ((c == 2 || Monkey_IsLookEnd_80033BBC() != 0) &&
                       (u16)(Monkey_Rand_80032E50() % 100) < D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].idleChance) {
                Monkey_StartIdle_80036320();
            } else if (D_800B4DC8_curMonkey->action == 2 &&
                       (u16)(Monkey_Rand_80032E50() % 100) < 10) {
                if ((Monkey_Rand_80032E50() & 1) == 0) {
                    Monkey_SetAction_80033240(0x27);
                } else {
                    Monkey_SetAction_80033240(0x28);
                }
            } else if (cond != 0) {
                if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[1] < D_800B4DC8_curMonkey->targetDist) {
                    Monkey_SetAction_80033240(0x18);
                } else {
                    Monkey_SetAction_80033240(0x19);
                }
            } else {
                rnd = Monkey_Rand_80032E50() % 100;
                if (rnd < 9) {
                    Monkey_StartAction17_8003643C();
                } else {
                    Monkey_SetAction_80033240(2);
                }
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
