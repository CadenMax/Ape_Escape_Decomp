#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct UnkB4DD4 {
    char pad0[0x1C];
    s32 animTableBOfs;                  // offset of the bank-B animTable (node animations, actions 0x32-0x34; with Game.monkeyAnimB)
} UnkB4DD4;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4_monkeyHeader;
extern Game D_800EC410_game;

extern void Monkey_NodeAnimParams_80034C28(s16, s16 *, s16 *, s16 *, s16 *);
extern void Monkey_SetDir8_80036BF0(s16);
extern void Monkey_RestartAnim_800331D0(void);

void Monkey_StartNodeAnim_80035938(s16 node) {
    s16 dir8;
    Monkey *m;

    D_800B4DC8_curMonkey->action = 0x32;
    Monkey_NodeAnimParams_80034C28(node, &D_800B4DC8_curMonkey->nodeAnim, &dir8, &D_800B4DC8_curMonkey->nodeAnimEndless, &D_800B4DC8_curMonkey->nodeAnimLoops);
    m = D_800B4DC8_curMonkey;
    m->animData = D_800EC410_game.monkeyAnimB;
    m->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableBOfs);
    m->flags.b[0] = 0;
    Monkey_SetDir8_80036BF0(dir8);
    Monkey_RestartAnim_800331D0();
}
