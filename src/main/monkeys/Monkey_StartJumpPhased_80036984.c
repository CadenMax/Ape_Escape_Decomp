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
    Monkey *m;
    s32 prevNode;
    Unk16C *anim;

    m = D_800B4DC8_curMonkey;
    prevNode = m->nodeHistory[1];
    m->animOfs = 3;
    m->action = 0x2C;
    m->avoidNode = prevNode;
    Monkey_RestartAnim_800331D0(prevNode);

    anim = (Unk16C *)D_800B4DC8_curMonkey->animTable;
    D_800B4DC8_curMonkey->animSpan = (anim->unk112 - anim->unk110) + 1;
    Monkey_RefreshNodeDest_800355FC(D_800B4DC8_curMonkey);
    Monkey_SolveJump_800364DC();
    Monkey_SpawnFootEffect_80038F20();
    Monkey_QueueVoice_80033764(0x44, 3);
    Monkey_QueueVoice_80033764(0x45,
                  ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk2 -
                      ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].unk0);
    return 1;
}
