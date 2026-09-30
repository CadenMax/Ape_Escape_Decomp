#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
} Entry18;

extern s16 D_800AEC48_roomMonkeyCount;
extern u8 D_800B4DB4_noMonkeyData;
extern Entry18 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[8];
extern Game D_800EC410_game;

void Monkeys_SaveStates_800334E8(void) {
    s32 i;
    u8 v;

    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if (D_800AEC48_roomMonkeyCount == 0 || D_800B4DB4_noMonkeyData != 0) {
            D_800EC410_game.savedMonkeyStates[i] = 0;
        } else if (D_800E55C0_monkeys[i].state == 4 && (D_800B4DC0_monkeyNodes[D_800E55C0_monkeys[i].nodeHistory[1]].unk0 & 0x400) && D_800E55C0_monkeys[i].action == 0x2B) {
            D_800EC410_game.savedMonkeyStates[i] = 5;
        } else if (D_800B4DC8_curMonkey->state == 1) {
            D_800EC410_game.savedMonkeyStates[i] = 0;
        } else if (D_800B4DC8_curMonkey->state == 3) {
            D_800EC410_game.savedMonkeyStates[i] = 2;
        } else {
            D_800EC410_game.savedMonkeyStates[i] = D_800E55C0_monkeys[i].state;
        }
    }
}
