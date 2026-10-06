#include "ctx.h"
#include "monkey.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Monkey *D_800B4DC8_curMonkey;

extern s32 VectorNormalSS(Vec3s *src, Vec3s *dst);

void Monkey_StepTurnLerp_8003C588(void) {
    Monkey *p = D_800B4DC8_curMonkey;

    p->dir.vx = p->turnFrom.vx + (p->turnTo.vx - p->turnFrom.vx) * (p->turnTotal - p->turnLeft) / p->turnTotal;
    p->dir.vy = p->turnFrom.vy + (p->turnTo.vy - p->turnFrom.vy) * (p->turnTotal - p->turnLeft) / p->turnTotal;
    p->dir.vz = p->turnFrom.vz + (p->turnTo.vz - p->turnFrom.vz) * (p->turnTotal - p->turnLeft) / p->turnTotal;
    VectorNormalSS((Vec3s *)&p->dir, (Vec3s *)&p->dir);
    D_800B4DC8_curMonkey->turnLeft--;
}
