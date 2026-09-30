#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct UnkB4DD4 {
    char pad0[0x18];
    s32 unk18;
    s32 unk1C;
} UnkB4DD4;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4_monkeyHeader;
extern Game D_800EC410_game;

extern void Monkey_RestartAnim_800331D0(void);

void Monkey_SetAction_80033240(s32 arg0) {
    if (D_800B4DC8_curMonkey->action != arg0) {
        D_800B4DC8_curMonkey->action = arg0;
        if ((u32) (D_800B4DC8_curMonkey->action - 0x32) < 3U) {
            D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimB;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->unk1C);
        } else if (D_800B4DC8_curMonkey->animData != D_800EC410_game.monkeyAnimA) {
            D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimA;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->unk18);
            Monkey_RestartAnim_800331D0();
        }
        Monkey_RestartAnim_800331D0();
    }
}
