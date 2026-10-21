#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 D_800AEC3C_monkeyTick;
extern u32 D_800AEC40_monkeyClock;
extern s16 D_800AEC46_aliveMonkeys;
extern s16 D_800AECF0_prevTotalMonkeys;
extern s16 D_800AECF2_prevAliveMonkeys;
extern u8 D_800B4DB4_noMonkeyData;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[];

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsHitReacting_80033CA0(void);
extern void Monkeys_ThinkNear_800424F4(void);
extern void Monkeys_UpdateNear_80042B88(void);
extern void Monkeys_ReturnZero_8003A354(void);
extern void Monkeys_UpdateVoiceQueue_800337E4(void);
extern void Monkeys_SelectNearest_800426E4(void);

// Monkey driver, called by Game_InGame on every non-exit frame (transitionReq != 6). Sets D_800AEC40_monkeyClock (its own
// tick in the Monkey_StageKind368OrRoom46 mode, else Game.frame), walks the 8 slots of
// D_800E55C0_monkeys (setting D_800B4DC8_curMonkey), then, when there is monkey data and
// D_800EC410_game+0x818C > 0: Monkeys_ThinkNear (unless freezeFlags bit 1), Monkeys_UpdateNear,
// Monkeys_ReturnZero_8003A354 and the voice queue, and re-picks the near set with Monkeys_SelectNearest
// when the total or alive count changes or every 30 frames.
s32 Monkeys_Update_80042E38(void) {
    s16 i;

    D_800AEC3C_monkeyTick++;

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        D_800AEC40_monkeyClock = D_800AEC3C_monkeyTick;
    } else {
        D_800AEC40_monkeyClock = D_800EC410_game.frame;
    }

    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if ((u32)((D_800B4DC8_curMonkey->flags.w >> 21) & 1) == 1) {
            if (D_800B4DC8_curMonkey->state != 4 || Monkey_IsHitReacting_80033CA0() == 0) {
                D_800B4DC8_curMonkey->unk154 = -1;
                D_800B4DC8_curMonkey->flags.w &= ~0x200000;
            }
        }

        if (D_800B4DC8_curMonkey->unk158 > 0) {
            D_800B4DC8_curMonkey->unk158--;
        }
    }

    if (D_800B4DB4_noMonkeyData == 0 && D_800EC410_game.totalMonkeys > 0) {
        if (!(D_800EC410_game.freezeFlags & 2)) {
            Monkeys_ThinkNear_800424F4();
        }

        Monkeys_UpdateNear_80042B88();
        Monkeys_ReturnZero_8003A354();
        Monkeys_UpdateVoiceQueue_800337E4();

        if (D_800AECF0_prevTotalMonkeys != D_800EC410_game.totalMonkeys || D_800AECF2_prevAliveMonkeys != D_800AEC46_aliveMonkeys || D_800AEC40_monkeyClock % 30 == 0) {
            Monkeys_SelectNearest_800426E4();
        }

        D_800AECF0_prevTotalMonkeys = D_800EC410_game.totalMonkeys;
        D_800AECF2_prevAliveMonkeys = D_800AEC46_aliveMonkeys;
    }
}
