#include "ctx.h"
#include "monkey.h"

typedef struct Unk16C {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    s32 unk4;
} Unk16C;

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern u32 D_800AEC40_monkeyClock;

extern s32 Monkey_AnimId_80032EA4(void);
extern void Monkey_SpawnFootEffect_80038F20(void);
extern s32 Monkey_SetAction_80033240(s32);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsSwimming_80033C20(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void Monkey_DecideAlert_80037570(void);
extern void Monkey_DecideCalm_80037928(void);
extern s32 Monkey_DetectTarget_800405E4(s32);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern s32 Monkey_ReachedDest_8003518C(void);
extern void Monkey_PlanTurn_8003C224(void);
extern void Monkey_StepTurnLerp_8003C588(void);
extern s32 Monkey_InNodeAnim_80033C00(void);
extern s32 Monkey_StartEdgeAction_80036CF0(void);
extern s16 Monkey_PickRunAttack_80037440(void);
extern void Monkey_ThrowRunning_800342BC(s16);
extern s32 Monkey_LostSightLimit_80033020(void);
extern void ApplyMatrixSV(s16 *, s16 *, s16 *);

void MonkeyAct_MoveAlert_8003C6F4(void) {
    Monkey *p;
    s16 tmp;
    u8 c;
    s32 prev;

    c = D_800B4DC8_curMonkey->action;
    if (c == 3 || c == 8) {
        Monkey_SpawnFootEffect_80038F20();
    }

    c = D_800B4DC8_curMonkey->action;
    if (((c == 0x24 || c == 8) &&
         ((Unk16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start == D_800B4DC8_curMonkey->animFrame - 10) ||
        ((c = D_800B4DC8_curMonkey->action, c == 0x1A || c == 0x35) &&
         D_800AEC40_monkeyClock % 300 != 0)) {
        if ((s16)Monkey_DetectTarget_800405E4(0) != 0) {
            D_800B4DC8_curMonkey->flags.b[1] = 0;
        } else {
            D_800B4DC8_curMonkey->flags.b[1]++;
        }
    }

    if (Monkey_ReachedDest_8003518C() != 0) {
        if (Monkey_SelectNode_8003B094(1, 1) != 0) {
            prev = D_800B4DC8_curMonkey->action;
            Monkey_DecideAlert_80037570();

            if (D_800B4DC8_curMonkey->action != 9 && Monkey_InNodeAnim_80033C00() == 0) {
                Monkey_PlanTurn_8003C224();
            }

            if (D_800B4DC8_curMonkey->action != prev) {
                return;
            }
        } else {
            if (Monkey_StageKind368OrRoom46_80033A0C() == 0 && D_800B4DC8_curMonkey->action != 9 &&
                Monkey_InNodeAnim_80033C00() == 0) {
                c = D_800B4DC8_curMonkey->action;
                if (c != 0x3D && c != 0x1A && c != 0x35 &&
                    Monkey_IsSwimming_80033C20() == 0 && D_800B4DC8_curMonkey->targetDist >= 200) {
                    Monkey_SetAction_80033240(0);
                    return;
                }
            }

            Monkey_SelectNode_8003B094(0, 0);
            Monkey_StartEdgeAction_80036CF0();

            if (D_800B4DC8_curMonkey->action != 9 && Monkey_InNodeAnim_80033C00() == 0) {
                Monkey_PlanTurn_8003C224();
            }
        }
    }

    if (Monkey_ActionRunning_80033A5C() != 0) {
        if (D_800AEC40_monkeyClock % 5 == 0 && Monkey_DetectTarget_800405E4(1) != 0) {
            Monkey_SelectNode_8003B094(0, 0);

            if (D_800B4DC8_curMonkey->action != 9 && Monkey_InNodeAnim_80033C00() == 0) {
                Monkey_PlanTurn_8003C224();
            }

            return;
        }

        if ((D_800B4DC8_curMonkey->animFrame - ((Unk16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) % 5 == 0 &&
            ((D_800B4DC8_curMonkey->flags.w >> 23) & 1) && D_800B4DC8_curMonkey->action == 8) {
            tmp = Monkey_PickRunAttack_80037440();
            if (tmp != 100) {
                Monkey_ThrowRunning_800342BC(tmp);
            }
        }

        if (Monkey_IsSwimming_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->turnLeft > 0) {
                Monkey_StepTurnLerp_8003C588();
            }
        } else {
            p = D_800B4DC8_curMonkey;
            if (p->turnSteps > 0 && D_800B4DB0_monParams[p->id].speed2 != 0) {
                ApplyMatrixSV((s16 *)&p->mat, (s16 *)&p->dir, (s16 *)&p->dir);
                D_800B4DC8_curMonkey->turnSteps--;
            }
        }

        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }

        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
        return;
    }

    if (Monkey_DetectTarget_800405E4(0) != 0) {
        Monkey_SelectNode_8003B094(0, 0);
        Monkey_DecideAlert_80037570();

        if (D_800B4DC8_curMonkey->action != 9 && Monkey_InNodeAnim_80033C00() == 0) {
            Monkey_PlanTurn_8003C224();
        }
    } else if ((Monkey_InRoom29_35_43_800339AC() == 0 &&
                D_800B4DC8_curMonkey->flags.b[1] >= Monkey_LostSightLimit_80033020()) ||
               (Monkey_InRoom29_35_43_800339AC() != 0 && D_800B4DC8_curMonkey->flags.b[1] != 0)) {
        D_800B4DC8_curMonkey->flags.b[1] = 0;
        Monkey_DecideCalm_80037928();
    } else {
        Monkey_DecideAlert_80037570();
    }
}
