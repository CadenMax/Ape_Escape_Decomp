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
extern void Monkey_SpawnFootEffect_80038F20(void);
extern s32 func_800303E0(s32 a);

void Monkey_StartJumpUp_80036A54(void) {
    s32 temp;

    D_800B4DC8_curMonkey->action = 0x31;
    Monkey_RestartAnim_800331D0();

    D_800B4DC8_curMonkey->actionTime = 0;
    D_800B4DC8_curMonkey->animOfs = 7;
    D_800B4DC8_curMonkey->jumpStart.vx = D_800B4DC8_curMonkey->posX;
    D_800B4DC8_curMonkey->jumpStart.vy = D_800B4DC8_curMonkey->posY;
    D_800B4DC8_curMonkey->jumpStart.vz = D_800B4DC8_curMonkey->posZ;

    D_800B4DC8_curMonkey->animSpan = (((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end -
                          ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) + 1;

    temp = func_800303E0(40000);
    D_800B4DC8_curMonkey->jumpVel.vz = 0;
    D_800B4DC8_curMonkey->jumpVel.vx = 0;
    D_800B4DC8_curMonkey->actionLen = temp / 10;
    D_800B4DC8_curMonkey->jumpVel.vy = D_800B4DC8_curMonkey->actionLen * 4;
    Monkey_QueueVoice_80033764(0x47, 3);
    Monkey_SpawnFootEffect_80038F20();
}
