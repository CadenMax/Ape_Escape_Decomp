#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct UnkB4DD4 {
    char pad0[0x18];
    s32 animTableAOfs;                  // offset of the bank-A animTable ({start,end} per anim id; with Game.monkeyAnimA)
    s32 animTableBOfs;                  // offset of the bank-B animTable (node animations, actions 0x32-0x34; with Game.monkeyAnimB)
} UnkB4DD4;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4_monkeyHeader;
extern Game D_800EC410_game;

extern void Monkey_RestartAnim_800331D0(void);

void Monkey_SetAction_80033240(s32 act) {
    if (D_800B4DC8_curMonkey->action != act) {
        D_800B4DC8_curMonkey->action = act;
        if ((u32) (D_800B4DC8_curMonkey->action - 0x32) < 3U) {
            D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimB;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableBOfs);
        } else if (D_800B4DC8_curMonkey->animData != D_800EC410_game.monkeyAnimA) {
            D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimA;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableAOfs);
            Monkey_RestartAnim_800331D0();
        }

        Monkey_RestartAnim_800331D0();
    }
}
