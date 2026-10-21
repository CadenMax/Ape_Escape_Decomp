#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u32 unk4;
} Sub16C;

extern Monkey *D_800B4DC8_curMonkey;

extern int Monkey_AnimId_80032EA4(void);
extern s32 Monkey_SetAction_80033240(s32);
extern void Monkey_RestartAnim_800331D0(void);
extern void Monkey_StepAnim_800330E8(void);
extern void Monkey_NodePos_80034F18(u16, VECTOR *);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsSwimming_80033C20(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_SelectNode_8003B094(s32, s32);
extern void Monkey_Decide_800378E0(void);
extern s32 Monkey_EdgeY_80040D1C(s32);

s32 MonkeyAct_JumpPhased_8003F88C(void) {
    VECTOR nodePos;
    u16 t;
    u8 c;

    c = D_800B4DC8_curMonkey->action;
    t = D_800B4DC8_curMonkey->actionTime;

    switch (c) {
    case 0x2C:
        if (Monkey_ActionRunning_80033A5C() == 0) {
            D_800B4DC8_curMonkey->action = 0x2D;
        }
        break;
    case 0x2D:
    default:
        if ((s16) t >= (s32) D_800B4DC8_curMonkey->actionLen) {
            D_800B4DC8_curMonkey->action = 0x2E;
            Monkey_RestartAnim_800331D0();
            Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &nodePos);
            // dead branch: action was just set to 0x2E
            if (D_800B4DC8_curMonkey->action == 0x1D) {
                D_800B4DC8_curMonkey->posX = nodePos.vx;
                D_800B4DC8_curMonkey->posY = nodePos.vy;
                D_800B4DC8_curMonkey->posZ = nodePos.vz;
            }
        } else {
            if (D_800B4DC8_curMonkey->animFrame < ((Sub16C *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end) {
                Monkey_StepAnim_800330E8();
            }

            D_800B4DC8_curMonkey->posX = D_800B4DC8_curMonkey->jumpStart.vx + (D_800B4DC8_curMonkey->jumpVel.vx >> 12) * (s16) t;
            D_800B4DC8_curMonkey->posZ = D_800B4DC8_curMonkey->jumpStart.vz + (D_800B4DC8_curMonkey->jumpVel.vz >> 12) * (s16) t;
            D_800B4DC8_curMonkey->posY =
                (Monkey_EdgeY_80040D1C(1) < D_800B4DC8_curMonkey->jumpStart.vy + (D_800B4DC8_curMonkey->jumpVel.vy * (s16) t) / 4096 +
                                        ((s16) t * 300) * (s16) t / 100)
                    ? Monkey_EdgeY_80040D1C(1)
                    : D_800B4DC8_curMonkey->jumpStart.vy + (D_800B4DC8_curMonkey->jumpVel.vy * (s16) t) / 4096 +
                          ((s16) t * 300) * (s16) t / 100;
            D_800B4DC8_curMonkey->actionTime = D_800B4DC8_curMonkey->actionTime + 1;
        }
        break;
    case 0x2E:
        if (Monkey_ActionRunning_80033A5C() == 0) {
            if (Monkey_SelectNode_8003B094(1, 0) != 0) {
                Monkey_Decide_800378E0();
            } else if (Monkey_StageKind368OrRoom46_80033A0C() == 0) {
                c = D_800B4DC8_curMonkey->action;
                if (c != 9 && c != 0x3D && c != 0x1A && c != 0x35 && Monkey_IsSwimming_80033C20() == 0) {
                    Monkey_SetAction_80033240(0);
                }
            }
        }
        break;
    }
}
