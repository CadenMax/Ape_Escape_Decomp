#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type18_Fly_8013EEF4(Zako *arg0, s32 arg1, s32 arg2) {
    if ((arg0->flags.h[1] & 1) == arg1) {
        Zako_StepSpeedRamp_80056DE4(arg0, 0x32, 0xA, 0);
    }
    if (arg2 != 0) {
        Zako_WalkToXZ_80055AC0(arg0, (s16)D_800EC2A0_player.posX, (s16)D_800EC2A0_player.posZ, (s32) ((u16)arg0->unkA8 << 0x10) >> 0x13);
        arg0->velY = (s16) ((D_800EC2A0_player.posY - arg0->posY) >> 2);
    } else {
        arg0->velY = 0;
        arg0->turnLeft = 0;
    }
    Obj_ApplyVelocity_80055510(arg0);
}
