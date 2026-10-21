#include "ctx.h"
#include "monkey.h"

// the chase target: only its position is read here
typedef struct Struct800B4DB8 {
    char unk00[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
} Struct800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_IsIdleOrLooking_80033B30(void);
extern void Monkey_UpdateDest_80035494(void);
extern s32 Vec_Distance_800346A4(s32 *, s32 *);
extern s32 Monkey_TargetAngle_8003457C(void);

void Monkey_UpdateTargetInfo_80039B50(void) {
    if (Monkey_IsIdleOrLooking_80033B30() == 0) {
        Monkey_UpdateDest_80035494();
    }

    D_800B4DC8_curMonkey->targetDist = Vec_Distance_800346A4(&D_800B4DC8_curMonkey->posX, &D_800B4DB8_monkeyTarget->posX);
    D_800B4DC8_curMonkey->targetAngle = Monkey_TargetAngle_8003457C();
}
