#include "ctx.h"
#include "monkey.h"

typedef struct UnkEntry {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkEntry;

typedef struct Unk16C {
    u8 pad[0x110];
    u16 unk110;
    u16 unk112;
} Unk16C;

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Monkey_RestartAnim_800331D0(s32);
extern int Monkey_AnimId_80032EA4(void);
extern void Monkey_RefreshNodeDest_800355FC(Monkey *arg0);
extern void Monkey_SolveJump_800364DC(void);
extern void Monkey_SpawnFootEffect_80038F20(void);

s32 Monkey_StartJumpPhased_80036984(void) {
    Monkey *p;
    s32 temp;
    Unk16C *q;

    p = D_800B4DC8_curMonkey;
    temp = p->nodeHistory[1];
    p->animOfs = 3;
    p->action = 0x2C;
    p->avoidNode = temp;
    Monkey_RestartAnim_800331D0(temp);

    q = (Unk16C *)D_800B4DC8_curMonkey->animTable;
    D_800B4DC8_curMonkey->animSpan = (q->unk112 - q->unk110) + 1;
    Monkey_RefreshNodeDest_800355FC(D_800B4DC8_curMonkey);
    Monkey_SolveJump_800364DC();
    Monkey_SpawnFootEffect_80038F20();
    Monkey_QueueVoice_80033764(0x44, 3);
    Monkey_QueueVoice_80033764(0x45,
                  ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk2 -
                      ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk0);
    return 1;
}
