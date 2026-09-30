#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 vx;
    s16 vxh;
    u16 vy;
    s16 vyh;
    u16 vz;
    s16 vzh;
    long pad;
} UVec;

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_NodePos_80034F18(u16 arg0, UVec *arg1);
extern s32 Vec_DistanceXZV_8003475C(VECTOR *, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern int abs(int);

void Monkey_ClassifyEdge_80035390(void) {
    VECTOR pos0;
    VECTOR pos1;
    s32 dist;
    s32 distXZ;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], (UVec *)&pos0);
    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], (UVec *)&pos1);
    dist = Vec_Distance_800346A4(&pos0, &pos1);
    distXZ = Vec_DistanceXZV_8003475C(&pos0, &pos1);
    if (dist != 0) {
        if (abs((distXZ * 100) / dist) < 0xB) {
            goto ok;
        }
    }
    D_800B4DC8_curMonkey->climbDir = 0;
    return;
ok:
    if (pos1.vy > pos0.vy) {
        D_800B4DC8_curMonkey->climbDir = 1;
        return;
    }
    D_800B4DC8_curMonkey->climbDir = 2;
}
