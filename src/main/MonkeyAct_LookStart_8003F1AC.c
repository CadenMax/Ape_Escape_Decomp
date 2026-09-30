#include "ctx.h"
#include "monkey.h"

typedef struct StructAEA20 {
    s32 unk0;
    u32 unk4;
} StructAEA20;

extern Monkey *D_800B4DC8_curMonkey;
extern u32 D_800AEC40_monkeyClock;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];

extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_DecideAlert_80037570(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_DetectTarget_800405E4(s32 a);
extern s32 func_800339AC(void);
extern s32 Monkey_AlertVoice_800356E0(void);
extern void Monkey_StartNotice_80035800(void);

void MonkeyAct_LookStart_8003F1AC(void) {
    Monkey *p;
    u8 var;
    u16 r;

    if (Monkey_ActionRunning_80033A5C() != 0) {
        if (((D_800AEC40_monkeyClock + D_800B4DC8_curMonkey->id) % 3) == 0 && Monkey_DetectTarget_800405E4(1) != 0) {
            if (func_800339AC() != 0 ||
                ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 6) & 1) == 0) {
                Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
                Monkey_DecideAlert_80037570();
            } else {
                D_800B4DC8_curMonkey->alerted = 1;
                Monkey_StartNotice_80035800();
            }
        }
    } else {
        r = Monkey_Rand_80032E50();
        p = D_800B4DC8_curMonkey;
        p->lookTime = (r % 20) + 0xA;
        switch (p->action) {
        case 0xD:
            var = 0xE;
            break;
        case 0x10:
            var = 0x11;
            break;
        case 0x13:
            var = 0x14;
            break;
        case 0x3A:
            var = 0x3B;
            break;
        default:
            return;
        }
        p->action = var;
    }
}
