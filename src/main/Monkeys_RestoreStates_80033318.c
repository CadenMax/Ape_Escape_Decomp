#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    u16 unk10;
    u8 pad12[6];
} Entry18;

extern Entry18 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[8];
extern Game D_800EC410_game;

extern void Zako_SignalBySpawn_80052CC0(s16, s32);
extern void Zako_GetHomeBySpawn_80052D24(s16, s32 *);
extern void Monkey_SetAction_80033240(s32);

void Monkeys_RestoreStates_80033318(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if (D_800EC410_game.savedMonkeyStates[i] == 4) {
            D_800E55C0_monkeys[i].state = 0;
        } else {
            D_800E55C0_monkeys[i].state = D_800EC410_game.savedMonkeyStates[i];
        }
        if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].unk0 & 0x400) {
            if (D_800B4DC8_curMonkey->state == 2) {
                Zako_SignalBySpawn_80052CC0((s16)D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, 4);
            } else if (D_800B4DC8_curMonkey->state == 5) {
                Zako_SignalBySpawn_80052CC0((s16)D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, 4);
                D_800B4DC8_curMonkey->state = 0;
                Zako_GetHomeBySpawn_80052D24((s16)D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, &D_800B4DC8_curMonkey->posX);
                Monkey_SetAction_80033240(0x2B);
            }
        }
    }
}
