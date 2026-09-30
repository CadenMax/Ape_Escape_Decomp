#include "ctx.h"
#include "monkey.h"

typedef struct UnkAEA20 {
    u32 unk0;
    u32 unk4;
} UnkAEA20;

extern Monkey *D_800B4DC8_curMonkey;
extern u32 D_800AEC40_monkeyClock;
extern UnkAEA20 D_800AEA20_monkeyActionInfo[];

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern s32 Monkey_IsSwimming_80033C20(void);
extern void Monkey_DecideAlert_80037570(void);
extern void Monkey_DecideCalm_80037928(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_DetectTarget_800405E4(s32 a);
extern s32 func_800339AC(void);
extern s32 Monkey_AlertVoice_800356E0(void);
extern void Monkey_StartNotice_80035800(void);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern s32 Monkey_ReachedDest_8003518C(void);
extern void Monkey_PlanTurn_8003C224(void);
extern void Monkey_StepTurnLerp_8003C588(void);
extern void func_800300D0(void *a, void *b, void *c);

void MonkeyAct_MoveCalm_8003D9F4(void) {
    VECTOR pos0;
    VECTOR pos1;
    u32 clock;
    s32 prevAction;

    clock = D_800AEC40_monkeyClock + D_800B4DC8_curMonkey->id;
    if ((clock % 3) == 0 && Monkey_DetectTarget_800405E4(1) != 0) {
        if (func_800339AC() != 0 || ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 6) & 1) == 0) {
            Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
            Monkey_DecideAlert_80037570();
        } else {
            D_800B4DC8_curMonkey->alerted = 1;
            Monkey_StartNotice_80035800();
        }
        return;
    }

    if (Monkey_ReachedDest_8003518C() != 0) {
        prevAction = D_800B4DC8_curMonkey->action;
        if (D_800B4DC8_curMonkey->turnSteps > 0) {
            if (D_800B4DC8_curMonkey->action == 0x1A || D_800B4DC8_curMonkey->action == 0x35) {
                Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &pos0);
                Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &pos1);
                D_800B4DC8_curMonkey->dest.vx = pos0.vx - pos1.vx;
                D_800B4DC8_curMonkey->dest.vz = pos0.vz - pos1.vz;
            }
        }
        Monkey_SelectNode_8003B094(1, 0);
        Monkey_DecideCalm_80037928();
        if (D_800B4DC8_curMonkey->action != 9) {
            Monkey_PlanTurn_8003C224();
        }
        if (D_800B4DC8_curMonkey->action != prevAction) {
            return;
        }
    }

    if (Monkey_ActionRunning_80033A5C() != 0) {
        if (Monkey_IsSwimming_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->turnLeft > 0) {
                Monkey_StepTurnLerp_8003C588();
            }
        } else if (D_800B4DC8_curMonkey->turnSteps > 0) {
            func_800300D0(&D_800B4DC8_curMonkey->mat, &D_800B4DC8_curMonkey->dir, &D_800B4DC8_curMonkey->dir);
            D_800B4DC8_curMonkey->turnSteps--;
        }
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }
        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
    } else {
        Monkey_DecideCalm_80037928();
    }
}
