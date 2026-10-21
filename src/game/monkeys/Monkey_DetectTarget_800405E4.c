#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 pad0[0x70];
    s32 stateFlags;                     // 0x70 Player.stateFlags; low nibble indexes MonParams.sight[] (read only when the target is the player)
} Struct4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern Struct4DB8 *D_800B4DB8_monkeyTarget;
extern u8 D_800B4DC4_monkeyTargetIsRcCar;

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_LineOfSight_80040214(s32);

s32 Monkey_DetectTarget_800405E4(u32 sector) {
    s32 k;
    s32 angle;
    s32 flag;
    s32 ok;
    u32 v;

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        D_800B4DC8_curMonkey->flags.w |= 0x10000000;
        return 1;
    }

    k = 1;

    if (D_800B4DC4_monkeyTargetIsRcCar == 0) {
        k = D_800B4DB8_monkeyTarget->stateFlags & 0xF;
    }

    if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[k] > D_800B4DC8_curMonkey->targetDist || D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[7] > D_800B4DC8_curMonkey->targetDist) {
        if (D_800B4DC8_curMonkey->action == 3 || D_800B4DC8_curMonkey->action == 8) {
            D_800B4DC8_curMonkey->flags.w |= 0x20000000;
            D_800B4DC8_curMonkey->flags.w |= 0x10000000;
            return 1;
        }

        if (k == 7) {
            D_800B4DC8_curMonkey->flags.w |= 0x10000000;
        return 1;
        }

        angle = D_800B4DC8_curMonkey->targetAngle;
        flag = 0;

        switch (sector) {
        case 0:
        default:
            flag = 1;
            ok = 1;
            break;
        case 1:
            flag = 1;
            ok = (angle >= 0 && angle < 0x239) || (angle >= 0xDC8 && angle < 0x1001);
            break;
        case 2:
            ok = angle >= 0x1C8 && angle < 0x639;
            break;
        case 3:
            ok = angle >= 0x5C8 && angle < 0xA39;
            break;
        case 4:
            ok = angle >= 0x9C8 && angle < 0xE39;
            break;
        }

        if (ok) {
            v = Monkey_LineOfSight_80040214(flag) & 1;
            D_800B4DC8_curMonkey->flags.w = (D_800B4DC8_curMonkey->flags.w & ~0x20000000) | (v << 29);
            D_800B4DC8_curMonkey->flags.w = (D_800B4DC8_curMonkey->flags.w & ~0x10000000) | (v << 28);
            return v;
        }

        D_800B4DC8_curMonkey->flags.w &= ~0x20000000;
        D_800B4DC8_curMonkey->flags.w &= ~0x10000000;
        return 0;
    }

    D_800B4DC8_curMonkey->flags.w &= ~0x20000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x10000000;
    return 0;
}
