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
    VECTOR sp10;
    VECTOR sp20;
    s32 dist;
    s32 diff;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], (UVec *)&sp10);
    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], (UVec *)&sp20);
    dist = Vec_Distance_800346A4(&sp10, &sp20);
    diff = Vec_DistanceXZV_8003475C(&sp10, &sp20);
    if (dist != 0) {
        if (abs((diff * 100) / dist) < 0xB) {
            goto ok;
        }
    }
    D_800B4DC8_curMonkey->climbDir = 0;
    return;
ok:
    if (sp20.vy > sp10.vy) {
        D_800B4DC8_curMonkey->climbDir = 1;
        return;
    }
    D_800B4DC8_curMonkey->climbDir = 2;
}
