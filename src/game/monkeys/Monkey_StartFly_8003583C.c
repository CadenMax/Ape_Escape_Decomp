#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_SpawnFootEffect_80038F20(s32);
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern void Monkey_FindEdge_8003B8A0(s16, s16, s16 *, Monkey *);
extern s32 Sound_StartLoop_8008839C(s32, s32, s32);

s32 Monkey_StartFly_8003583C(void) {
    VECTOR center;
    s16 len[4];
    s32 prev;
    s32 temp;
    s16 angle;

    prev = D_800B4DC8_curMonkey->action;
    Monkey_SetAction_80033240(0x1E);

    D_800B4DC8_curMonkey->hp = 0x3E8;
    D_800B4DC8_curMonkey->flyTime = 0;
    D_800B4DC8_curMonkey->flags.w |= 0x80000000;
    D_800B4DC8_curMonkey->collFlags = -0x4000;
    D_800B4DC8_curMonkey->flags.w &= 0xFEFFFFFF;
    Monkey_FindEdge_8003B8A0(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0], len, D_800B4DC8_curMonkey);

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &center);
    D_800B4DC8_curMonkey->flyCenterX = center.vx;
    D_800B4DC8_curMonkey->flyCenterY = center.vy;
    angle = len[0];
    temp = center.vz;
    D_800B4DC8_curMonkey->flyRadius = angle;
    D_800B4DC8_curMonkey->flyCenterZ = temp;
    Monkey_SpawnFootEffect_80038F20(temp);

    if ((prev == 0x1E) || (prev == 0x20)) {
        return 1;
    }

    D_800B4DC8_curMonkey->loopSnd0 = Sound_StartLoop_8008839C(1, 0x6050, D_800B4DC8_curMonkey->id);
    return 1;
}
