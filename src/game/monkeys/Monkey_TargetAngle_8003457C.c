#include "ctx.h"
#include "monkey.h"

typedef struct Unk800B4DB8 {
    char unk00[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
} Unk800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Vec_AngleXZ_800344E8(VECTOR *, VECTOR *);

s32 Monkey_TargetAngle_8003457C(void) {
    VECTOR facing;
    VECTOR toTarget;
    s32 angle;

    facing.vx = D_800B4DC8_curMonkey->dir.vx;
    facing.vy = 0;
    facing.vz = D_800B4DC8_curMonkey->dir.vz;
    toTarget.vx = D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX;
    toTarget.vy = 0;
    toTarget.vz = D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ;
    angle = Vec_AngleXZ_800344E8(&facing, &toTarget);
    if (angle <= 0) {
        angle += 0x1000;
    }

    return angle;
}
