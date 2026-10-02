#include "ctx.h"
#include "monkey.h"

typedef struct UnkEntry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u16 unk4;
    u16 unk6;
} UnkEntry;

typedef struct Unk16C {
    u8 pad[0x110];
    u16 anim22Start;                    // animTable[0x22].start (0x110 = 0x22 * 8)
    u16 anim22End;                      // animTable[0x22].end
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
    D_800B4DC8_curMonkey->animSpan = (anim->anim22End - anim->anim22Start) + 1;
    Monkey_RefreshNodeDest_800355FC(D_800B4DC8_curMonkey);
    Monkey_SolveJump_800364DC();
    Monkey_SpawnFootEffect_80038F20();
    Monkey_QueueVoice_80033764(0x44, 3);
    Monkey_QueueVoice_80033764(0x45,
                  ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end -
                      ((UnkEntry *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start);
    return 1;
}
