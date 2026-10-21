#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u16 unk4;
    u16 unk6;
} UnkEntry;

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_RestartAnim_800331D0();
extern int Monkey_AnimId_80032EA4(void);
extern void Monkey_RefreshNodeDest_800355FC(void);
extern void Monkey_SolveJump_800364DC(void);
extern void Monkey_SpawnFootEffect_80038F20(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);

s32 Monkey_StartJump_80035A9C(void) {
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    p->action = 4;
    p->avoidNode = p->nodeHistory[1];
    Monkey_RestartAnim_800331D0();
    D_800B4DC8_curMonkey->animOfs = 5;
    D_800B4DC8_curMonkey->animSpan = (((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end -
                          ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) + 1;
    Monkey_RefreshNodeDest_800355FC();
    Monkey_SolveJump_800364DC();
    Monkey_SpawnFootEffect_80038F20();

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        Monkey_QueueVoice_80033764(0xB1, 0);
        Monkey_QueueVoice_80033764(0x11, 0);
        Monkey_QueueVoice_80033764(0x13, (((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end -
                             ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) - 1);
    } else {
        Monkey_QueueVoice_80033764(0x44, 3);
        Monkey_QueueVoice_80033764(0x45, (((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end -
                             ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) + 1);
    }

    return 1;
}
