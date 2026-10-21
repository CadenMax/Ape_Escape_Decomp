#include "ctx.h"
#include "monkey.h"

typedef struct Obj {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
} Obj;

extern Monkey *D_800B4DC8_curMonkey;
extern s32 D_800AEC40_monkeyClock;
extern u8 D_800B4DC4_monkeyTargetIsRcCar;
extern Obj *D_800B4DB8_monkeyTarget;
extern MATRIX D_800E7980_viewMatrix;

extern void Model_GetRootTrans_800154FC(Obj *, SVECTOR *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 Vec_DistanceXZ_800345F4(s32 *, SVECTOR *);
extern s32 SquareRoot0(s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);

extern int abs(int);

s32 Monkey_LineOfSight_80040214(s32 mode) {
    SVECTOR tp;
    s32 stepx;
    s32 stepz;
    u8 flagY;
    u8 flagXZ;
    s32 mx;
    s32 my;
    s32 dist;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 mz;
    s32 i;
    s32 dy;
    s16 i16;
    s32 px;
    s32 pz;
    s16 h;
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    if (m->targetDist < 0xFA) {
        return 1;
    }

    if (mode == 1 && ((D_800AEC40_monkeyClock + m->id) & 1) == 0) {
        return (m->flags.w >> 28) & 1;
    }

    if (D_800B4DC4_monkeyTargetIsRcCar == 0) {
        Model_GetRootTrans_800154FC(D_800B4DB8_monkeyTarget, &tp);
    } else {
        tp.vx = D_800B4DB8_monkeyTarget->posX;
        tp.vy = D_800B4DB8_monkeyTarget->posY;
        tp.vz = D_800B4DB8_monkeyTarget->posZ;
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    dist = Vec_DistanceXZ_800345F4(&D_800B4DC8_curMonkey->posX, &tp);
    if (dist == 0) {
        return 1;
    }

    tx = tp.vx;
    ty = tp.vy;
    my = D_800B4DC8_curMonkey->posY - 0x7D;
    tz = tp.vz;
    mx = D_800B4DC8_curMonkey->posX;
    mz = D_800B4DC8_curMonkey->posZ;
    if (tx == mx && tz == mz) {
        return 1;
    }

    m = D_800B4DC8_curMonkey;
    flagY = abs(my - ty) < 100;
    flagXZ = abs(mx - tx) > abs(mz - tz);
    dy = my - ty;
    stepz = ((m->posZ - tp.vz) << 12) / dist;
    stepx = ((m->posX - tp.vx) << 12) / dist;

    for (i = 1;; i++) {
        i16 = i;
        if (i16 >= dist / SquareRoot0(0x20000)) {
            break;
        }

        px = tx + SquareRoot0(0x20000) * i16 * stepx / 4096;
        pz = tz + SquareRoot0(0x20000) * i16 * stepz / 4096;

        if (flagY) {
            if (Ground_GetHeight_80043420(px, my, pz) - ty < -200) {
                return 0;
            }
        } else {
            if (flagXZ) {
                h = ty + dy * (px - tx) / (mx - tx);
            } else {
                h = ty + dy * (pz - tz) / (mz - tz);
            }

            if (Ground_GetHeight_80043420(px, h, pz) - h < -50) {
                return 0;
            }
        }
    }

    return 1;
}
