#include "ctx.h"
#include "monkey.h"

typedef struct Unk800B4DB8 {
    u8 pad0[0x70];
    u32 stateFlags;                     // 0x70 Player.stateFlags when the target is the player (with the RC car as target this reads RCCar.active); (low nibble < 2) picks sight[1]
} Unk800B4DB8;

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsIdleOrLooking_80033B30(void);
extern MonParams *D_800B4DB0_monParams;
extern Unk800B4DB8 *D_800B4DB8_monkeyTarget;
extern Monkey *D_800B4DC8_curMonkey;

// True when the target is within the param-set distance +0xC[1] (target posture 0/1) or +0x1A (3x in action 0x33); 0 in the Monkey_StageKind368OrRoom46_80033A0C mode and while idle or looking (Monkey_IsIdleOrLooking) with flags bit19.
s32 Monkey_TargetNear_800361D4(void) {
    s32 flag;

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        return 0;
    }

    if (Monkey_IsIdleOrLooking_80033B30() != 0) {
        if (((D_800B4DC8_curMonkey->flags.w >> 19) & 1) != 0) {
            return 0;
        }
    }

    flag = (D_800B4DB8_monkeyTarget->stateFlags & 0xF) < 2U;
    if (flag != 0) {
        if (D_800B4DC8_curMonkey->targetDist < D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[flag]) {
            return 1;
        }
    }

    if (D_800B4DC8_curMonkey->action == 0x33) {
        if (D_800B4DC8_curMonkey->targetDist < D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[7] * 3) {
            return 1;
        }
    }

    return D_800B4DC8_curMonkey->targetDist < D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[7];
}
