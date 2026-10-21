#include "ctx.h"
#include "monkey.h"

typedef struct Unk16CEntry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u16 unk4;
    u16 unk6;
} Unk16CEntry;

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern int Monkey_AnimId_80032EA4(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsSwimming_80033C20(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_SelectNode_8003B094(s32, s32);
extern void Monkey_Decide_800378E0(void);

void MonkeyAct_JumpUp_8003FD9C(void) {
    s16 t;
    u16 x;
    u8 c;

    t = D_800B4DC8_curMonkey->actionTime;
    x = D_800B4DC8_curMonkey->actionTime;

    if (t < D_800B4DC8_curMonkey->actionLen) {
        if (D_800B4DC8_curMonkey->action != 0x1D) {
            if (t < (D_800B4DC8_curMonkey->actionLen >> 1)) {
                if (D_800B4DC8_curMonkey->animFrame < ((Unk16CEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start + (u16)D_800B4DC8_curMonkey->animOfs) {
                    D_800B4DC8_curMonkey->animFrame = D_800B4DC8_curMonkey->animFrame + 1;
                }
            } else if (t >= (s32) (D_800B4DC8_curMonkey->actionLen - ((u16)D_800B4DC8_curMonkey->animSpan >> 1))) {
                if (Monkey_ActionRunning_80033A5C() != 0) {
                    D_800B4DC8_curMonkey->animFrame = D_800B4DC8_curMonkey->animFrame + 1;
                }
            }

            D_800B4DC8_curMonkey->animFrame = (D_800B4DC8_curMonkey->animFrame < ((Unk16CEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end)
                ? D_800B4DC8_curMonkey->animFrame
                : ((Unk16CEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end;
            D_800B4DC8_curMonkey->posY =
                (Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ) <
                 D_800B4DC8_curMonkey->jumpStart.vy - D_800B4DC8_curMonkey->jumpVel.vy * (s16) x + ((s16) x * 400) * (s16) x / 100)
                    ? Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ)
                    : D_800B4DC8_curMonkey->jumpStart.vy - D_800B4DC8_curMonkey->jumpVel.vy * (s16) x + ((s16) x * 400) * (s16) x / 100;
        }

        D_800B4DC8_curMonkey->actionTime = D_800B4DC8_curMonkey->actionTime + 1;
    } else if (Monkey_SelectNode_8003B094(1, 0) != 0) {
        Monkey_Decide_800378E0();
    } else if (Monkey_StageKind368OrRoom46_80033A0C() == 0) {
        c = D_800B4DC8_curMonkey->action;
        if (c != 9 && c != 0x3D && c != 0x1A && c != 0x35 && Monkey_IsSwimming_80033C20() == 0) {
            Monkey_SetAction_80033240(0);
        }
    }
}
