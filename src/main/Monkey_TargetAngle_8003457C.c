#include "ctx.h"
#include "monkey.h"

typedef struct Unk800B4DB8 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Vec_AngleXZ_800344E8(VECTOR *, VECTOR *);

s32 Monkey_TargetAngle_8003457C(void) {
    VECTOR sp10;
    VECTOR sp20;
    s32 var_v0;

    sp10.vx = D_800B4DC8_curMonkey->dir.vx;
    sp10.vy = 0;
    sp10.vz = D_800B4DC8_curMonkey->dir.vz;
    sp20.vx = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    sp20.vy = 0;
    sp20.vz = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    var_v0 = Vec_AngleXZ_800344E8(&sp10, &sp20);
    if (var_v0 <= 0) {
        var_v0 += 0x1000;
    }
    return var_v0;
}
