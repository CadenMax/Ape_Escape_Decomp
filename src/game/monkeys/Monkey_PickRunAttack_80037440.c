#include "ctx.h"
#include "monkey.h"

extern s16 D_800EC38A_playerHurtTimer;
extern MonkeyAttackSlot D_800AEC94_monkeyAttackSlots[];
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_TryAttack_8003712C(s32 arg0);

s32 Monkey_PickRunAttack_80037440(void) {
    s32 index;
    s32 i;

    if (D_800EC38A_playerHurtTimer != 0) {
        return 0x64;
    }

    for (i = 0; i < 0xC; i++) {
        index = Monkey_Rand_80032E50() & 7;
        if (((D_800AEC94_monkeyAttackSlots[index].classes >> 1) & 1) != 0) {
            if (Monkey_TryAttack_8003712C(index) != 0) {
                return index;
            }
        }
    }

    return 0x64;
}
