#include "ctx.h"
#include "monkey.h"

extern MonParams *D_800B4DB0_monParams;
extern Monkey *D_800B4DC8_curMonkey;

s32 Monkey_AttackChance_80037088(s16 attack) {
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    if (m->ignoreTargetCount <= 0) {
        return D_800B4DB0_monParams[m->id].attacks[attack].chance;
    }

    if (attack == 7) {
        return D_800B4DB0_monParams[m->id].attacks[7].chance * 100;
    }

    // other attacks while ignoreTargetCount > 0 fall off the end with no return value
}
