#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct UnkB4DD4 {
    char pad0[0x1C];
    s32 unk1C;
} UnkB4DD4;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4_monkeyHeader;
extern Game D_800EC410_game;

extern void Monkey_NodeAnimParams_80034C28(s16, s16 *, s16 *, s16 *, s16 *);
extern void Monkey_SetDir8_80036BF0(s16);
extern void Monkey_RestartAnim_800331D0(void);

void Monkey_StartNodeAnim_80035938(s16 arg0) {
    s16 sp18;
    Monkey *p;

    D_800B4DC8_curMonkey->action = 0x32;
    Monkey_NodeAnimParams_80034C28(arg0, &D_800B4DC8_curMonkey->nodeAnim, &sp18, &D_800B4DC8_curMonkey->unk244, &D_800B4DC8_curMonkey->nodeAnimLoops);
    p = D_800B4DC8_curMonkey;
    p->animData = D_800EC410_game.monkeyAnimB;
    p->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->unk1C);
    p->flags.b[0] = 0;
    Monkey_SetDir8_80036BF0(sp18);
    Monkey_RestartAnim_800331D0();
}
