#include "ctx.h"
#include "monkey.h"

typedef struct Struct800B4DB8 {
    char pad0[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
    char pad30[0x60 - 0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x248 - 0x66];
    s32 unk248;
} Struct800B4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Math_Angle_800349D4(s32, s32);
extern void func_80030FC0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, MATRIX *, MATRIX *);

void Monkey_TurnToTarget_8003CC5C(s32 step) {
    SVECTOR rot;
    MATRIX mat;
    s32 ang;
    s32 diff;

    D_800B4DC8_curMonkey->flags.w |= 0x02000000;
    ang = -Math_Angle_800349D4(D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ,
                         D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX);
    diff = -Math_Angle_800349D4(D_800B4DC8_curMonkey->dir.vz, D_800B4DC8_curMonkey->dir.vx) - ang;
    if (abs(diff) >= step + 0x2D) {
        if (diff < 0) {
            rot.vx = 0;
            rot.vy = step;
            rot.vz = 0;
        } else {
            rot.vx = 0;
            rot.vy = -step;
            rot.vz = 0;
        }
        func_80030FC0(&rot, &mat);
        func_800300D0(&mat, (MATRIX *)&D_800B4DC8_curMonkey->dir,
                      (MATRIX *)&D_800B4DC8_curMonkey->dir);
    }
}
