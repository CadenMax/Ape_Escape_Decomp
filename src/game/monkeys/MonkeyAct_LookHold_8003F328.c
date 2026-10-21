#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_RestartAnim_800331D0(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern void Monkey_DecideAlert_80037570(void);
extern s32 Monkey_DetectTarget_800405E4(s32 a);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern s32 Monkey_AlertVoice_800356E0(void);
extern void Monkey_StartNotice_80035800(void);
extern void Monkey_StartEdgeAction_80036CF0(void);

void MonkeyAct_LookHold_8003F328(void) {
    s32 mode;
    s32 t;

    D_800B4DC8_curMonkey->lookTime--;
    t = (u16) D_800B4DC8_curMonkey->lookTime;
    if ((t & 7) == 0) {
        switch (D_800B4DC8_curMonkey->action) {
        case 0xE:
            mode = 2;
            break;
        case 0x11:
            mode = 4;
            break;
        case 0x14:
            mode = 3;
            break;
        case 0x3B:
            mode = 1;
            break;
        default:
            mode = 0;
            break;
        }

        if (Monkey_DetectTarget_800405E4(mode) != 0) {
            D_800B4DC8_curMonkey->alerted = 1;

            if (Monkey_InRoom29_35_43_800339AC() != 0) {
                Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
                Monkey_DecideAlert_80037570();
            } else {
                D_800B4DC8_curMonkey->alerted = 1;
                Monkey_StartNotice_80035800();
            }
        }
    } else if ((s16) t < 0) {
        switch (D_800B4DC8_curMonkey->action) {
        case 0xE:
            D_800B4DC8_curMonkey->action = 0xF;
            break;
        case 0x11:
            D_800B4DC8_curMonkey->action = 0x12;
            break;
        case 0x14:
            D_800B4DC8_curMonkey->action = 0x15;
            break;
        default:
            D_800B4DC8_curMonkey->action = 0x3C;
            break;
        }

        Monkey_RestartAnim_800331D0();
    } else if (Monkey_ActionRunning_80033A5C() != 0) {
        Monkey_StartEdgeAction_80036CF0();
    } else {
        Monkey_RestartAnim_800331D0();
    }
}
